"""Hardware-independent tests: never changes host power settings."""
import importlib.machinery
from pathlib import Path
import subprocess
import unittest
from unittest.mock import patch

SCRIPT = Path(__file__).resolve().parents[2] / 'scripts/system/plain-performance'
performance = importlib.machinery.SourceFileLoader('plain_performance', str(SCRIPT)).load_module()


class PerformanceTests(unittest.TestCase):
    def test_profiles_detect_only_supported_backend_names(self):
        result = subprocess.CompletedProcess([], 0, '* balanced:\n    Driver: test\n  power-saver:\n    Driver: test\n')
        with patch.object(performance, 'command', return_value=result):
            self.assertEqual(performance.available_profiles(), {'balanced', 'power-saver'})

    def test_unsupported_profile_does_not_apply(self):
        with patch.object(performance, 'available_profiles', return_value={'balanced'}), patch.object(performance.subprocess, 'run') as run:
            with self.assertRaises(ValueError): performance.apply('gaming')
            run.assert_not_called()

    def test_gaming_requests_supported_performance_only(self):
        with patch.object(performance, 'available_profiles', return_value={'performance'}), patch.object(performance.subprocess, 'run') as run:
            performance.apply('gaming')
            run.assert_called_once_with(['powerprofilesctl', 'set', 'performance'], check=True, timeout=30)

    def test_temperature_and_gpu_absence_are_handled(self):
        with patch.object(performance.glob, 'glob', return_value=[]):
            self.assertEqual(performance.temperatures(), [])
            self.assertEqual(performance.gpu_usage(), [])

    def test_permission_or_backend_errors_propagate(self):
        with patch.object(performance, 'available_profiles', return_value={'balanced'}), patch.object(performance.subprocess, 'run', side_effect=subprocess.CalledProcessError(1, 'powerprofilesctl')):
            with self.assertRaises(subprocess.CalledProcessError): performance.apply('balanced')


if __name__ == '__main__': unittest.main()

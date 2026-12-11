"""Test the read-only release checker without network access."""
import contextlib
import importlib.machinery
import io
from pathlib import Path
import sys
import unittest
from unittest.mock import patch

path = Path(__file__).resolve().parents[2] / 'scripts/system/plain-update-check'
checker = importlib.machinery.SourceFileLoader('plain_update_check', str(path)).load_module()


class Response:
    def __init__(self, body): self.body = body
    def __enter__(self): return self
    def __exit__(self, *args): pass
    def read(self, size): return self.body[:size]


class UpdateCheckTests(unittest.TestCase):
    def run_check(self, body):
        with patch.object(sys, 'argv', ['plain-update-check']), patch.object(checker.urllib.request, 'urlopen', return_value=Response(body)) as call, contextlib.redirect_stdout(io.StringIO()) as output, contextlib.redirect_stderr(io.StringIO()):
            result = checker.main()
        return result, output.getvalue(), call

    def test_release_is_read_only_and_uses_fixed_official_url(self):
        result, output, call = self.run_check(b'{"tag_name":"v1", "body":"Notes"}')
        self.assertEqual(result, 0)
        self.assertIn('v1', output)
        self.assertIn('ne télécharge ni', output)
        self.assertEqual(call.call_args.args[0].full_url, checker.API)
        self.assertEqual(call.call_args.kwargs['timeout'], 15)

    def test_only_comparable_release_provenance_is_ordered(self):
        self.assertEqual(checker.compare_tags('v1.2.3', 'v1.3.0'), 1)
        self.assertEqual(checker.compare_tags('v1.2.3', 'v1.2.3'), 0)
        self.assertEqual(checker.compare_tags('v2.0.0', 'v1.2.3'), -1)
        for installed, latest in [('', 'v1.2.3'), ('v0.2.0-dev.1', 'v1.2.3'),
                                  ('v0.2.0', 'iso-20261210-2216'), ('v01.2.3', 'v1.2.3')]:
            self.assertIsNone(checker.compare_tags(installed, latest))

    def test_untrusted_terminal_sequences_are_removed(self):
        self.assertNotIn('\x1b', checker.safe_text('\x1b[2Jhello'))

    def test_invalid_response_is_reported(self):
        self.assertEqual(self.run_check(b'not json')[0], 1)
        self.assertEqual(self.run_check(b'{"tag_name":123}')[0], 1)
        self.assertEqual(self.run_check(b'x' * (checker.MAX_RESPONSE + 1))[0], 1)


if __name__ == '__main__': unittest.main()

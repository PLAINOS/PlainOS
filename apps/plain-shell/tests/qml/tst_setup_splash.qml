// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import QtTest
import PlainShell

TestCase {
    id: tc
    name: "SetupAndSplash"
    width: 900
    height: 700
    when: windowShown
    // Le TestCase doit être visible : sinon Qt rend tous ses enfants invisibles
    // et aucun clic ni aucune mesure de visibilité n'est fiable.
    visible: true

    Component { id: signalSpy; SignalSpy { } }
    Component {
        id: settingsStub
        QtObject {
            property bool wizardCompleted: false
            property string appearance: "dark"
            property var pinnedApps: []
            function setPinned(id, on) { }
        }
    }
    Component { id: wizardComponent; SetupWizard { width: 900; height: 700; apps: [ { appId: "x.desktop", name: "X" } ] } }
    Component { id: splashComponent; Splash { durationMs: 40; width: 900; height: 700 } }

    function test_wizardNavigationStaysInBounds() {
        const settings = createTemporaryObject(settingsStub, tc);
        const wizard = createTemporaryObject(wizardComponent, tc, { settings: settings });
        compare(wizard.step, 0);
        wizard.previousStep();
        compare(wizard.step, 0);
        for (let i = 0; i < 10; ++i)
            wizard.nextStep();
        compare(wizard.step, wizard.lastStep);
    }

    function test_wizardFinishMarksSetupCompleted() {
        const settings = createTemporaryObject(settingsStub, tc);
        const wizard = createTemporaryObject(wizardComponent, tc, { settings: settings });
        const finished = createTemporaryObject(signalSpy, tc, { target: wizard, signalName: "finished" });
        verify(!settings.wizardCompleted);
        wizard.complete();
        verify(settings.wizardCompleted);
        compare(finished.count, 1);
    }

    function test_splashFinishesAndHides() {
        const splash = createTemporaryObject(splashComponent, tc);
        const finished = createTemporaryObject(signalSpy, tc, { target: splash, signalName: "finished" });
        verify(splash.visible);
        tryCompare(finished, "count", 1, 3000);
        verify(!splash.visible);
    }
}

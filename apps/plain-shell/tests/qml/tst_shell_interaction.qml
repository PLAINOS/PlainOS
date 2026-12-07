// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import QtTest
import PlainShell

TestCase {
    id: tc
    name: "ShellInteraction"
    width: 900
    height: 700
    when: windowShown
    // Le TestCase doit être visible : sinon Qt rend tous ses enfants invisibles
    // et aucun clic ni aucune mesure de visibilité n'est fiable.
    visible: true

    Component { id: signalSpy; SignalSpy { } }
    Component { id: dockComponent; Dock { } }
    Component { id: lockComponent; LockScreen { width: 900; height: 700 } }
    Component { id: launcherComponent; Launcher { width: 900; height: 700; open: true } }
    Component {
        id: lockStub
        QtObject {
            property bool locked: true
            property string message: ""
            property int lockoutSeconds: 0
            property string userName: "alice"
            property int calls: 0
            property string lastSecret: ""
            function tryUnlock(secret) {
                calls += 1;
                lastSecret = secret;
                message = "Mot de passe incorrect.";
                return false;
            }
        }
    }
    Component {
        id: filterStub
        QtObject {
            property string filterText: ""
            property int launched: -1
            function launch(row) { launched = row; return true; }
        }
    }
    Component {
        id: appsModel
        ListModel {
            ListElement { appId: "a.desktop"; name: "Alpha"; icon: ""; comment: "" }
            ListElement { appId: "b.desktop"; name: "Beta"; icon: ""; comment: "" }
        }
    }

    function test_dockLaunchesTheClickedApplication() {
        const dock = createTemporaryObject(dockComponent, tc, {
            items: [ { appId: "a.desktop", name: "Alpha", icon: "" },
                     { appId: "b.desktop", name: "Beta", icon: "" } ]
        });
        verify(dock !== null);
        const spy = createTemporaryObject(signalSpy, tc, { target: dock, signalName: "launchRequested" });
        // Lanceur (gauche) puis Alpha : le centre du dock tombe sur Alpha.
        mouseClick(dock, dock.width / 2, dock.height / 2);
        compare(spy.count, 1);
        compare(spy.signalArguments[0][0], "a.desktop");
    }

    function test_dockLauncherButtonRequestsLauncher() {
        const dock = createTemporaryObject(dockComponent, tc, { items: [] });
        const spy = createTemporaryObject(signalSpy, tc, { target: dock, signalName: "launcherRequested" });
        mouseClick(dock, 40, dock.height / 2);
        compare(spy.count, 1);
    }

    function test_dockMagnifiesNearPointerOnly() {
        const dock = createTemporaryObject(dockComponent, tc, { items: [] });
        compare(dock.scaleFor(100), 1.0);          // pas de pointeur : aucune échelle
        dock.pointerX = 100;
        verify(dock.scaleFor(100) > 1.4);          // sous le pointeur : agrandi
        compare(dock.scaleFor(100 + dock.iconSize * 3), 1.0);  // loin : normal
    }

    function test_lockScreenCannotBeBypassed() {
        const stub = createTemporaryObject(lockStub, tc);
        const lock = createTemporaryObject(lockComponent, tc, { screen: stub });
        verify(lock !== null);
        const unlocked = createTemporaryObject(signalSpy, tc, { target: lock, signalName: "unlocked" });

        // Échap et fermeture implicite ne lèvent jamais le verrou.
        keyClick(Qt.Key_Escape);
        compare(stub.calls, 0);
        compare(unlocked.count, 0);

        // Bouton désactivé tant que le champ est vide.
        const field = findChild(lock, "passwordField");
        const button = findChild(lock, "unlockButton");
        verify(!button.enabled);

        field.text = "wrong";
        verify(button.enabled);
        mouseClick(button);
        compare(stub.calls, 1);
        compare(stub.lastSecret, "wrong");
        compare(field.text, "");          // le champ est vidé après chaque tentative
        compare(unlocked.count, 0);
        verify(stub.locked);
    }

    function test_launcherFiltersAndLaunchesFirstMatch() {
        const filter = createTemporaryObject(filterStub, tc);
        const model = createTemporaryObject(appsModel, tc);
        const launcher = createTemporaryObject(launcherComponent, tc, { model: model, filterModel: filter });
        const closed = createTemporaryObject(signalSpy, tc, { target: launcher, signalName: "closeRequested" });
        const search = findChild(launcher, "searchField");
        verify(search !== null);

        search.text = "bet";
        compare(filter.filterText, "bet");

        // Entrée lance la ligne courante et ferme le lanceur.
        search.forceActiveFocus();
        keyClick(Qt.Key_Return);
        compare(filter.launched, 0);
        compare(closed.count, 1);
    }
}

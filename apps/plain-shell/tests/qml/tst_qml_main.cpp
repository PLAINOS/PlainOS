// SPDX-License-Identifier: GPL-3.0-or-later
// Point d'entrée des tests Qt Quick (QuickTest) pour les composants QML du Plain Shell.
// Enregistre le même fournisseur d'icônes (image://icon) que l'application.
#include "IconProvider.h"

#include <QQmlEngine>
#include <QtQuickTest>

class ShellTestSetup : public QObject
{
    Q_OBJECT
public:
    void qmlEngineAvailable(QQmlEngine *engine)
    {
        engine->addImageProvider(QStringLiteral("icon"), new plainshell::IconProvider);
    }
};

QUICK_TEST_MAIN_WITH_SETUP(PlainShellQml, ShellTestSetup)

#include "tst_qml_main.moc"

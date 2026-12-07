// SPDX-License-Identifier: GPL-3.0-or-later
#include "ShellSettings.h"

#include <QTemporaryDir>
#include <QTest>

using namespace plainshell;

class TstSettings : public QObject
{
    Q_OBJECT

private slots:
    void defaultsAreSafe()
    {
        QTemporaryDir tmp;
        QVERIFY(tmp.isValid());
        ShellSettings settings(tmp.filePath(QStringLiteral("shell.conf")));
        QVERIFY(!settings.wizardCompleted());
        QCOMPARE(settings.appearance(), QStringLiteral("dark"));
        QCOMPARE(settings.pinnedApps(), ShellSettings::defaultPinnedApps());
    }

    void persistsAcrossInstances()
    {
        QTemporaryDir tmp;
        QVERIFY(tmp.isValid());
        const QString path = tmp.filePath(QStringLiteral("shell.conf"));
        {
            ShellSettings settings(path);
            settings.setWizardCompleted(true);
            settings.setAppearance(QStringLiteral("light"));
            settings.setPinned(QStringLiteral("org.plainos.Store.desktop"), false);
            settings.setPinned(QStringLiteral("org.example.App.desktop"), true);
        }
        ShellSettings again(path);
        QVERIFY(again.wizardCompleted());
        QCOMPARE(again.appearance(), QStringLiteral("light"));
        QVERIFY(!again.pinnedApps().contains(QStringLiteral("org.plainos.Store.desktop")));
        QVERIFY(again.pinnedApps().contains(QStringLiteral("org.example.App.desktop")));
    }

    void rejectsInvalidValues()
    {
        QTemporaryDir tmp;
        QVERIFY(tmp.isValid());
        ShellSettings settings(tmp.filePath(QStringLiteral("shell.conf")));
        settings.setAppearance(QStringLiteral("neon"));
        QCOMPARE(settings.appearance(), QStringLiteral("dark"));
        settings.setPinned(QStringLiteral("../../evil.desktop"), true);
        settings.setPinned(QStringLiteral("not-a-desktop-file"), true);
        settings.setPinned(QString(), true);
        QCOMPARE(settings.pinnedApps(), ShellSettings::defaultPinnedApps());
    }

    void pinningIsIdempotent()
    {
        QTemporaryDir tmp;
        QVERIFY(tmp.isValid());
        ShellSettings settings(tmp.filePath(QStringLiteral("shell.conf")));
        const QString id = QStringLiteral("org.kde.dolphin.desktop");
        settings.setPinned(id, true);
        settings.setPinned(id, true);
        QCOMPARE(settings.pinnedApps().count(id), 1);
    }
};

QTEST_APPLESS_MAIN(TstSettings)
#include "tst_settings.moc"

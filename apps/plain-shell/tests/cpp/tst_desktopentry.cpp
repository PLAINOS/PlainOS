// SPDX-License-Identifier: GPL-3.0-or-later
#include "DesktopEntry.h"

#include <QTest>

using namespace plainshell;

namespace {
ParseContext context(QStringList desktops = {QStringLiteral("KDE")})
{
    ParseContext ctx;
    ctx.locales = {QStringLiteral("fr_FR"), QStringLiteral("fr")};
    ctx.currentDesktops = std::move(desktops);
    ctx.programExists = [](const QString &program) { return program != QStringLiteral("absent-program"); };
    return ctx;
}

QByteArray entry(const QString &body)
{
    return QStringLiteral("[Desktop Entry]\nType=Application\n%1\n").arg(body).toUtf8();
}
}  // namespace

class TstDesktopEntry : public QObject
{
    Q_OBJECT

private slots:
    void parsesBasicEntry()
    {
        const auto e = parseDesktopEntry(entry("Name=Dolphin\nComment=Gestionnaire\nExec=dolphin %U\n"
                                               "Icon=system-file-manager\nCategories=System;FileTools;"),
                                         QStringLiteral("org.kde.dolphin.desktop"), context());
        QVERIFY(e.has_value());
        QCOMPARE(e->name, QStringLiteral("Dolphin"));
        QCOMPARE(e->comment, QStringLiteral("Gestionnaire"));
        QCOMPARE(e->icon, QStringLiteral("system-file-manager"));
        QCOMPARE(e->categories, (QStringList{QStringLiteral("System"), QStringLiteral("FileTools")}));
        QCOMPARE(e->argv, QStringList{QStringLiteral("dolphin")});
    }

    void choosesLocalizedName()
    {
        const auto e = parseDesktopEntry(entry("Name=Settings\nName[fr]=Paramètres\nName[de]=Einstellungen\nExec=x"),
                                         QStringLiteral("a.desktop"), context());
        QVERIFY(e.has_value());
        QCOMPARE(e->name, QStringLiteral("Paramètres"));
    }

    void rejectsNonLaunchableEntries_data()
    {
        QTest::addColumn<QString>("body");
        QTest::newRow("hidden") << QStringLiteral("Name=A\nExec=a\nHidden=true");
        QTest::newRow("nodisplay") << QStringLiteral("Name=A\nExec=a\nNoDisplay=true");
        QTest::newRow("no exec") << QStringLiteral("Name=A");
        QTest::newRow("no name") << QStringLiteral("Exec=a");
        QTest::newRow("only other desktop") << QStringLiteral("Name=A\nExec=a\nOnlyShowIn=GNOME;");
        QTest::newRow("not in kde") << QStringLiteral("Name=A\nExec=a\nNotShowIn=KDE;");
        QTest::newRow("missing tryexec") << QStringLiteral("Name=A\nExec=a\nTryExec=absent-program");
        QTest::newRow("invalid field code") << QStringLiteral("Name=A\nExec=a %X");
        QTest::newRow("unterminated quote") << QStringLiteral("Name=A\nExec=\"a b");
        QTest::newRow("env assignment") << QStringLiteral("Name=A\nExec=FOO=1 a");
    }

    void rejectsNonLaunchableEntries()
    {
        QFETCH(QString, body);
        QVERIFY(!parseDesktopEntry(entry(body), QStringLiteral("x.desktop"), context()).has_value());
    }

    void rejectsLinkType()
    {
        const QByteArray content = "[Desktop Entry]\nType=Link\nName=A\nExec=a\n";
        QVERIFY(!parseDesktopEntry(content, QStringLiteral("x.desktop"), context()).has_value());
    }

    void rejectsInvalidUtf8()
    {
        const QByteArray content = "[Desktop Entry]\nName=\xff\xfe\nExec=a\n";
        QVERIFY(!parseDesktopEntry(content, QStringLiteral("x.desktop"), context()).has_value());
    }

    void ignoresActionGroups()
    {
        const QByteArray content = "[Desktop Entry]\nName=Main\nExec=main\n\n"
                                   "[Desktop Action new]\nName=Autre\nExec=other\n";
        const auto e = parseDesktopEntry(content, QStringLiteral("x.desktop"), context());
        QVERIFY(e.has_value());
        QCOMPARE(e->argv, QStringList{QStringLiteral("main")});
    }

    void removesFieldCodesAndKeepsQuotedArguments()
    {
        const auto e = parseDesktopEntry(entry("Name=A\nExec=\"/opt/my app/run\" --name \"hello world\" %f %%"),
                                         QStringLiteral("x.desktop"), context());
        QVERIFY(e.has_value());
        QCOMPARE(e->argv, (QStringList{QStringLiteral("/opt/my app/run"), QStringLiteral("--name"),
                                       QStringLiteral("hello world"), QStringLiteral("%")}));
    }

    void splitExecHandlesEscapesInsideQuotes()
    {
        const auto argv = splitExec(QStringLiteral("prog \"a \\\"quoted\\\" \\\\ value\""));
        QVERIFY(argv.has_value());
        QCOMPARE(argv->at(1), QStringLiteral("a \"quoted\" \\ value"));
    }

    void splitExecRejectsBadEscapesInsideQuotes()
    {
        QVERIFY(!splitExec(QStringLiteral("prog \"a\\nb\"")).has_value());
    }

    void unescapeStringFollowsSpec()
    {
        QCOMPARE(unescapeString(QStringLiteral("a\\sb\\nc\\\\d")), QStringLiteral("a b\nc\\d"));
    }

    void percentCodeInsideQuotesIsHandled()
    {
        const auto argv = splitExec(QStringLiteral("prog \"x %u y\""));
        QVERIFY(argv.has_value());
        QCOMPARE(argv->at(1), QStringLiteral("x  y"));
    }
};

QTEST_APPLESS_MAIN(TstDesktopEntry)
#include "tst_desktopentry.moc"

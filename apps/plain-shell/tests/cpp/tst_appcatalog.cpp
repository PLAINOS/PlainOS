// SPDX-License-Identifier: GPL-3.0-or-later
#include "AppCatalog.h"
#include "AppFilterModel.h"
#include "TextUtils.h"

#include <QTemporaryDir>
#include <QTest>

using namespace plainshell;

namespace {
ParseContext context()
{
    ParseContext ctx;
    ctx.locales = {QStringLiteral("fr")};
    ctx.currentDesktops = {QStringLiteral("KDE")};
    ctx.programExists = [](const QString &) { return true; };
    return ctx;
}

void writeFile(const QString &path, const QString &content)
{
    QFile f(path);
    QVERIFY(f.open(QIODevice::WriteOnly | QIODevice::Text));
    f.write(content.toUtf8());
}

QString desktopFile(const QString &name, const QString &exec = QStringLiteral("true"))
{
    return QStringLiteral("[Desktop Entry]\nType=Application\nName=%1\nComment=Outil %1\n"
                          "Categories=Utility;\nExec=%2\n").arg(name, exec);
}
}  // namespace

class TstAppCatalog : public QObject
{
    Q_OBJECT

private slots:
    void sortsByNameAndSkipsInvalid()
    {
        QTemporaryDir tmp;
        QVERIFY(tmp.isValid());
        writeFile(tmp.filePath(QStringLiteral("b.desktop")), desktopFile(QStringLiteral("Zeta")));
        writeFile(tmp.filePath(QStringLiteral("a.desktop")), desktopFile(QStringLiteral("alpha")));
        writeFile(tmp.filePath(QStringLiteral("c.desktop")), QStringLiteral("[Desktop Entry]\nName=Hidden\nExec=x\nHidden=true\n"));
        writeFile(tmp.filePath(QStringLiteral("d.txt")), QStringLiteral("ignored"));

        AppCatalog catalog({tmp.path()}, context());
        QCOMPARE(catalog.count(), 2);
        QCOMPARE(catalog.data(catalog.index(0), AppCatalog::NameRole).toString(), QStringLiteral("alpha"));
        QCOMPARE(catalog.data(catalog.index(1), AppCatalog::NameRole).toString(), QStringLiteral("Zeta"));
        QCOMPARE(catalog.indexForId(QStringLiteral("b.desktop")), 1);
        QCOMPARE(catalog.indexForId(QStringLiteral("nope.desktop")), -1);
    }

    void earlierDirectoryOverridesLaterOne()
    {
        QTemporaryDir user, system;
        QVERIFY(user.isValid() && system.isValid());
        // L'utilisateur masque l'application système par un fichier de même nom.
        writeFile(user.filePath(QStringLiteral("app.desktop")),
                  QStringLiteral("[Desktop Entry]\nType=Application\nName=Masquée\nExec=x\nNoDisplay=true\n"));
        writeFile(system.filePath(QStringLiteral("app.desktop")), desktopFile(QStringLiteral("Système")));

        AppCatalog catalog({user.path(), system.path()}, context());
        QCOMPARE(catalog.count(), 0);
    }

    void launchUsesArgvWithoutShell()
    {
        QTemporaryDir tmp;
        QVERIFY(tmp.isValid());
        // Si un shell interprétait la valeur, « $(…) » créerait le fichier marqueur.
        const QString marker = tmp.filePath(QStringLiteral("pwned"));
        writeFile(tmp.filePath(QStringLiteral("evil.desktop")),
                  desktopFile(QStringLiteral("Evil"), QStringLiteral("/bin/echo $(touch %1)").arg(marker)));
        AppCatalog catalog({tmp.path()}, context());
        QCOMPARE(catalog.count(), 1);
        QVERIFY(catalog.launch(0));
        QTest::qWait(200);
        QVERIFY(!QFile::exists(marker));
    }

    void launchMissingProgramFails()
    {
        QTemporaryDir tmp;
        QVERIFY(tmp.isValid());
        writeFile(tmp.filePath(QStringLiteral("ghost.desktop")),
                  desktopFile(QStringLiteral("Ghost"), QStringLiteral("/nonexistent/plainos-ghost")));
        AppCatalog catalog({tmp.path()}, context());
        QCOMPARE(catalog.count(), 1);
        QVERIFY(!catalog.launch(0));
        QVERIFY(!catalog.launch(5));
    }

    void searchIgnoresAccentsAndCaseAndMatchesEveryWord()
    {
        QTemporaryDir tmp;
        QVERIFY(tmp.isValid());
        writeFile(tmp.filePath(QStringLiteral("edit.desktop")), desktopFile(QStringLiteral("Éditeur")));
        writeFile(tmp.filePath(QStringLiteral("term.desktop")), desktopFile(QStringLiteral("Terminal")));
        AppCatalog catalog({tmp.path()}, context());
        AppFilterModel model(&catalog);

        QCOMPARE(model.rowCount(), 2);
        model.setFilterText(QStringLiteral("EDITEUR"));
        QCOMPARE(model.rowCount(), 1);
        model.setFilterText(QStringLiteral("term outil"));
        QCOMPARE(model.rowCount(), 1);
        model.setFilterText(QStringLiteral("term éditeur"));
        QCOMPARE(model.rowCount(), 0);
        model.setFilterText(QString());
        QCOMPARE(model.rowCount(), 2);
    }

    void entryAtExposesSummary()
    {
        QTemporaryDir tmp;
        QVERIFY(tmp.isValid());
        writeFile(tmp.filePath(QStringLiteral("dolphin.desktop")),
                  QStringLiteral("[Desktop Entry]\nType=Application\nName=Dolphin\nIcon=system-file-manager\nExec=dolphin\n"));
        AppCatalog catalog({tmp.path()}, context());
        const QVariantMap e = catalog.entryAt(0);
        QCOMPARE(e.value(QStringLiteral("appId")).toString(), QStringLiteral("dolphin.desktop"));
        QCOMPARE(e.value(QStringLiteral("name")).toString(), QStringLiteral("Dolphin"));
        QCOMPARE(e.value(QStringLiteral("icon")).toString(), QStringLiteral("system-file-manager"));
        QVERIFY(catalog.entryAt(9).isEmpty());
    }

    void foldRemovesDiacritics()
    {
        QCOMPARE(text::fold(QStringLiteral("Éléphant Ça")), QStringLiteral("elephant ca"));
    }

    void stripMarkupRemovesTagsAndDecodesEntities()
    {
        QCOMPARE(text::stripMarkup(QStringLiteral("<b>Fait</b> &amp; <a href='x'>lien</a> &lt;ok&gt;")),
                 QStringLiteral("Fait & lien <ok>"));
        QVERIFY(text::stripMarkup(QString(900, QChar('a'))).size() <= 500);
    }
};

QTEST_APPLESS_MAIN(TstAppCatalog)
#include "tst_appcatalog.moc"

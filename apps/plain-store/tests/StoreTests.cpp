#include "Catalog.h"
#include "Safety.h"
#include "StoreBackend.h"
#include <QtTest>
class StoreTests : public QObject {
    Q_OBJECT
  private Q_SLOTS:
    void names() {
        QVERIFY(Safety::packageName("firefox-esr"));
        QVERIFY(Safety::packageName("libc6:amd64"));
        QVERIFY(!Safety::packageName("--help"));
        QVERIFY(!Safety::packageName("vlc;id"));
        QVERIFY(!Safety::packageName("$(id)"));
        QVERIFY(!Safety::packageName("../foo"));
    }
    void refs() {
        QVERIFY(Safety::flatpakRef("app/org.mozilla.firefox/x86_64/stable"));
        QVERIFY(!Safety::flatpakRef("--user"));
        QVERIFY(!Safety::flatpakRef("app/../../etc/passwd"));
    }
    void critical() {
        QVERIFY(Safety::protectedPackage("apt"));
        QVERIFY(Safety::protectedPackage("libc6:amd64"));
        QVERIFY(Safety::protectedPackage("linux-image-6.12.0-amd64"));
        QVERIFY(!Safety::protectedPackage("hello"));
    }
    void media() {
        QVERIFY(Safety::safeMedia("https://screenshots.debian.net/a.png"));
        QVERIFY(!Safety::safeMedia("file:///etc/shadow"));
        QVERIFY(!Safety::safeMedia("https://127.0.0.1/a.png"));
        QVERIFY(!Safety::safeMedia("https://screenshots.debian.net.evil/a.png"));
        QVERIFY(!Safety::safeMedia("http://screenshots.debian.net/a.png"));
    }
    void deb822() {
        auto m = Catalog::parseDeb822(
            "Package: hello\nVersion: 1\nDescription: first\n second\n\nPackage: other\n");
        QCOMPARE(m["Package"].toString(), "hello");
        QCOMPARE(m["Description"].toString(), "first\nsecond");
    }
    void installed() {
        auto m =
            Catalog::installedPackages("hello\tii \t1.0\nremoved\trc \t1.0\nunpacked\tiU \t1.0\n");
        QCOMPARE(m.size(), 1);
        QCOMPARE(m["hello"], "1.0");
    }
    void digest() {
        QVariantMap a{{"id", "a"}, {"action", "install"}}, b{{"id", "b"}, {"action", "update"}};
        QCOMPARE(Safety::fingerprint({a, b}), Safety::fingerprint({b, a}));
        QVERIFY(Safety::fingerprint({a}) != Safety::fingerprint({b}));
    }
    void missingFlatpakRemote() {
        auto cancel = FlatpakService::cancellable();
        auto result =
            FlatpakService::transact("install",
                                     {{"scope", "user"},
                                      {"remote", "plainos-test-nonexistent-remote"},
                                      {"package", "app/org.plainos.Nonexistent/x86_64/stable"}},
                                     QString(), cancel.get(), [](int, QString) {});
        QVERIFY(!result.ok);
        QVERIFY(!result.error.isEmpty());
        QVERIFY(!result.prepared);
    }
    void plainDescription() {
        QCOMPARE(Safety::plainText("<p>One</p><p>Two &amp; three</p>"),
                 QString("One\nTwo & three"));
    }
    void approvalGate() {
        qputenv("PLAIN_STORE_NO_AUTOLOAD", "1");
        StoreBackend b;
        QSignalSpy spy(&b, &StoreBackend::transactionFinished);
        b.approve("forged-token");
        QVERIFY(!b.busy());
        QVERIFY(b.pending().isEmpty());
        QCOMPARE(spy.size(), 0);
        b.requestFlathub();
        QVERIFY(!b.pending().isEmpty());
        b.approve("wrong-token");
        QVERIFY(!b.busy());
        QVERIFY(!b.pending().isEmpty());
        b.reject();
        QVERIFY(b.pending().isEmpty());
    }
    void realDetailsFlow() {
        qputenv("PLAIN_STORE_NO_AUTOLOAD", "1");
        StoreBackend b;
        b.reload();
        QTRY_VERIFY_WITH_TIMEOUT(!b.loading(), 30000);
        QVERIFY(b.catalogCount() > 10);
        b.openApp("apt:firefox-esr");
        QVERIFY(!b.selected().isEmpty());
        QTRY_VERIFY_WITH_TIMEOUT(!b.selected().value("detailsLoading").toBool(), 30000);
        QVERIFY(!b.selected().value("version").toString().isEmpty());
        QVERIFY(!b.selected().value("dependencies").toString().isEmpty());
    }
    void realAptRead() {
        auto d = Catalog::aptDetails("bash");
        QVERIFY2(d.contains("version"), qPrintable(d.value("error").toString()));
        QVERIFY(!d["version"].toString().isEmpty());
        QVERIFY(d["policy"].toString().contains("bash"));
    }
};
QTEST_GUILESS_MAIN(StoreTests)
#include "StoreTests.moc"

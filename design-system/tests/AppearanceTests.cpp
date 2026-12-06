#include "AppearanceController.h"
#include <QSettings>
#include <QTemporaryDir>
#include <QtTest>
#include <limits>
class AppearanceTests : public QObject {
    Q_OBJECT
  private Q_SLOTS:
    void defaultsAndPersistence() {
        QTemporaryDir dir;
        auto path = dir.filePath("appearance.ini");
        AppearanceController a(path);
        QVERIFY(a.darkMode());
        QCOMPARE(a.textScale(), 1.0);
        a.setDarkMode(false);
        a.setReducedMotion(true);
        a.setHighContrast(true);
        a.setTextScale(1.3);
        AppearanceController b(path);
        QVERIFY(!b.darkMode());
        QVERIFY(b.reducedMotion());
        QVERIFY(b.highContrast());
        QCOMPARE(b.textScale(), 1.3);
    }
    void syncBetweenInstances() {
        QTemporaryDir dir;
        auto path = dir.filePath("appearance.ini");
        AppearanceController a(path), b(path);
        a.setDarkMode(false);
        QTRY_VERIFY(!b.darkMode());
        a.setTextScale(1.15);
        QTRY_COMPARE(b.textScale(), 1.15);
    }
    void invalidScale() {
        QTemporaryDir dir;
        AppearanceController a(dir.filePath("a.ini"));
        a.setTextScale(0);
        a.setTextScale(2);
        a.setTextScale(std::numeric_limits<double>::quiet_NaN());
        QCOMPARE(a.textScale(), 1.0);
    }
    void malformedSettings() {
        QTemporaryDir dir;
        auto path = dir.filePath("a.ini");
        {
            QSettings s(path, QSettings::IniFormat);
            s.setValue("Theme/textScale", "nan");
            s.setValue("Theme/darkMode", "nonsense");
        }
        AppearanceController a(path);
        QCOMPARE(a.textScale(), 1.0);
        QVERIFY(a.darkMode());
    }
    void resetKeepsOtherSettings() {
        QTemporaryDir dir;
        auto path = dir.filePath("a.ini");
        {
            QSettings s(path, QSettings::IniFormat);
            s.setValue("Other/test", 42);
        }
        AppearanceController a(path);
        a.setDarkMode(false);
        a.setTextScale(1.6);
        QVERIFY(a.resetAppearance());
        QVERIFY(a.darkMode());
        QCOMPARE(a.textScale(), 1.0);
        QSettings s(path, QSettings::IniFormat);
        QCOMPARE(s.value("Other/test").toInt(), 42);
    }
    void writeFailure() {
        QTemporaryDir dir;
        QFile f(dir.filePath("not-a-directory"));
        QVERIFY(f.open(QIODevice::WriteOnly));
        f.close();
        AppearanceController a(f.fileName() + "/a.ini");
        a.setDarkMode(false);
        QVERIFY(!a.lastError().isEmpty());
        QVERIFY(a.darkMode());
    }
};
QTEST_GUILESS_MAIN(AppearanceTests)
#include "AppearanceTests.moc"

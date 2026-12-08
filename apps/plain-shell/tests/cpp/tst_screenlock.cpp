// SPDX-License-Identifier: GPL-3.0-or-later
#include "ScreenLock.h"

#include <QSignalSpy>
#include <QTest>

using namespace plainshell;

namespace {

// Authentificateur de test : accepte un seul secret et compte les appels.
class ScriptedAuthenticator final : public Authenticator
{
public:
    explicit ScriptedAuthenticator(QByteArray expected) : m_expected(std::move(expected)) {}
    AuthResult verify(const QString &, const QByteArray &secret) override
    {
        ++calls;
        return secret == m_expected ? AuthResult::Accepted : AuthResult::Rejected;
    }
    int calls = 0;

private:
    QByteArray m_expected;
};

}  // namespace

class TstScreenLock : public QObject
{
    Q_OBJECT

private slots:
    void startsUnlockedAndLocksOnRequest()
    {
        ScreenLock lock(nullptr, QStringLiteral("alice"));
        QVERIFY(!lock.isLocked());
        QSignalSpy spy(&lock, &ScreenLock::lockedChanged);
        lock.lock();
        QVERIFY(lock.isLocked());
        QCOMPARE(spy.count(), 1);
        lock.lock();  // idempotent
        QCOMPARE(spy.count(), 1);
        QCOMPARE(lock.userName(), QStringLiteral("alice"));
    }

    void failClosedWithoutRealAuthenticator()
    {
        // Sans authentificateur réel, aucun mot de passe ne déverrouille, même vide.
        ScreenLock lock(std::make_unique<UnavailableAuthenticator>(), QStringLiteral("alice"));
        lock.lock();
        QVERIFY(!lock.tryUnlock(QString()));
        QVERIFY(!lock.tryUnlock(QStringLiteral("password")));
        QVERIFY(lock.isLocked());
        QVERIFY(lock.message().contains(QStringLiteral("indisponible")));
        QCOMPARE(lock.failedAttempts(), 0);  // une indisponibilité n'est pas une erreur de mot de passe
    }

    void acceptedSecretUnlocks()
    {
        auto auth = std::make_unique<ScriptedAuthenticator>("secret");
        ScriptedAuthenticator *probe = auth.get();
        ScreenLock lock(std::move(auth), QStringLiteral("alice"));
        lock.lock();
        QVERIFY(!lock.tryUnlock(QStringLiteral("wrong")));
        QVERIFY(lock.isLocked());
        QVERIFY(lock.tryUnlock(QStringLiteral("secret")));
        QVERIFY(!lock.isLocked());
        QCOMPARE(probe->calls, 2);
        QCOMPARE(lock.failedAttempts(), 0);
    }

    void lockoutAfterRepeatedFailures()
    {
        qint64 clock = 5000000;
        auto auth = std::make_unique<ScriptedAuthenticator>("secret");
        ScriptedAuthenticator *probe = auth.get();
        ScreenLock lock(std::move(auth), QStringLiteral("alice"));
        lock.setClock([&clock] { return clock; });
        lock.lock();

        for (int i = 0; i < ScreenLock::kMaxAttempts; ++i)
            QVERIFY(!lock.tryUnlock(QStringLiteral("bad")));
        QCOMPARE(probe->calls, ScreenLock::kMaxAttempts);
        QVERIFY(lock.lockoutSeconds() > 0);

        // Pendant le blocage, l'authentificateur n'est même pas sollicité.
        QVERIFY(!lock.tryUnlock(QStringLiteral("secret")));
        QCOMPARE(probe->calls, ScreenLock::kMaxAttempts);
        QVERIFY(lock.isLocked());

        clock += ScreenLock::kLockoutMs;
        QCOMPARE(lock.lockoutSeconds(), 0);
        QVERIFY(lock.tryUnlock(QStringLiteral("secret")));
    }

    void unlockedLockIsNoOp()
    {
        ScreenLock lock(std::make_unique<UnavailableAuthenticator>(), QStringLiteral("alice"));
        QVERIFY(lock.tryUnlock(QStringLiteral("anything")));
        QVERIFY(!lock.isLocked());
    }
};

QTEST_APPLESS_MAIN(TstScreenLock)
#include "tst_screenlock.moc"

// SPDX-License-Identifier: GPL-3.0-or-later
#include "ScreenLock.h"

#include <QDateTime>

#include <algorithm>

namespace plainshell {

AuthResult UnavailableAuthenticator::verify(const QString &user, const QByteArray &secret)
{
    Q_UNUSED(user);
    Q_UNUSED(secret);
    return AuthResult::Unavailable;
}

ScreenLock::ScreenLock(std::unique_ptr<Authenticator> authenticator, QString userName, QObject *parent)
    : QObject(parent)
    , m_authenticator(authenticator ? std::move(authenticator) : std::make_unique<UnavailableAuthenticator>())
    , m_userName(std::move(userName))
{
}

bool ScreenLock::isLocked() const
{
    return m_locked;
}

QString ScreenLock::message() const
{
    return m_message;
}

int ScreenLock::lockoutSeconds() const
{
    const qint64 remaining = m_lockedUntil - now();
    return remaining > 0 ? static_cast<int>((remaining + 999) / 1000) : 0;
}

QString ScreenLock::userName() const
{
    return m_userName;
}

int ScreenLock::failedAttempts() const
{
    return m_failedAttempts;
}

void ScreenLock::setClock(std::function<qint64()> clock)
{
    m_clock = std::move(clock);
}

qint64 ScreenLock::now() const
{
    return m_clock ? m_clock() : QDateTime::currentMSecsSinceEpoch();
}

void ScreenLock::setMessage(const QString &message)
{
    if (m_message != message) {
        m_message = message;
        emit messageChanged();
    }
}

void ScreenLock::lock()
{
    if (m_locked)
        return;
    m_locked = true;
    emit lockedChanged();
}

bool ScreenLock::tryUnlock(const QString &password)
{
    if (!m_locked)
        return true;

    if (lockoutSeconds() > 0) {
        setMessage(QStringLiteral("Trop de tentatives. Réessayez dans %1 s.").arg(lockoutSeconds()));
        return false;
    }

    QByteArray secret = password.toUtf8();
    const AuthResult result = m_authenticator->verify(m_userName, secret);
    // Effacement best-effort du tampon d'octets : le mot de passe ne reste pas en mémoire.
    std::fill(secret.begin(), secret.end(), '\0');
    secret.clear();

    switch (result) {
    case AuthResult::Accepted:
        m_locked = false;
        m_failedAttempts = 0;
        m_lockedUntil = 0;
        setMessage(QString());
        emit lockedChanged();
        return true;
    case AuthResult::Rejected:
        ++m_failedAttempts;
        if (m_failedAttempts >= kMaxAttempts) {
            m_failedAttempts = 0;
            m_lockedUntil = now() + kLockoutMs;
            setMessage(QStringLiteral("Trop de tentatives. Réessayez dans %1 s.").arg(lockoutSeconds()));
        } else {
            setMessage(QStringLiteral("Mot de passe incorrect."));
        }
        return false;
    case AuthResult::Unavailable:
        setMessage(QStringLiteral("Déverrouillage indisponible : aucun authentificateur système "
                                  "n'est configuré. Le verrou reste actif."));
        return false;
    }
    return false;
}

}  // namespace plainshell

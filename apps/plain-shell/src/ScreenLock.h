// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include <QByteArray>
#include <QObject>
#include <QString>

#include <functional>
#include <memory>

namespace plainshell {

enum class AuthResult { Accepted, Rejected, Unavailable };

// Vérifie un secret pour un utilisateur. L'implémentation réelle (PAM ou
// ext-session-lock) n'existe pas encore : voir docs/plain-shell/SECURITY.md.
class Authenticator
{
public:
    virtual ~Authenticator() = default;
    virtual AuthResult verify(const QString &user, const QByteArray &secret) = 0;
};

// Échec fermé : rien ne déverrouille tant qu'aucun authentificateur réel n'est branché.
class UnavailableAuthenticator final : public Authenticator
{
public:
    AuthResult verify(const QString &user, const QByteArray &secret) override;
};

// Verrou d'écran. Le mot de passe n'est jamais stocké ni journalisé ; le
// tampon d'octets est effacé après chaque vérification.
class ScreenLock : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool locked READ isLocked NOTIFY lockedChanged)
    Q_PROPERTY(QString message READ message NOTIFY messageChanged)
    Q_PROPERTY(int lockoutSeconds READ lockoutSeconds NOTIFY messageChanged)
    Q_PROPERTY(QString userName READ userName CONSTANT)

public:
    static constexpr int kMaxAttempts = 5;
    static constexpr qint64 kLockoutMs = 30000;

    ScreenLock(std::unique_ptr<Authenticator> authenticator, QString userName, QObject *parent = nullptr);

    bool isLocked() const;
    QString message() const;
    int lockoutSeconds() const;
    QString userName() const;
    int failedAttempts() const;

    void setClock(std::function<qint64()> clock);

    Q_INVOKABLE void lock();
    // Retourne true si le verrou est levé.
    Q_INVOKABLE bool tryUnlock(const QString &password);

signals:
    void lockedChanged();
    void messageChanged();

private:
    qint64 now() const;
    void setMessage(const QString &message);

    std::unique_ptr<Authenticator> m_authenticator;
    QString m_userName;
    bool m_locked = false;
    int m_failedAttempts = 0;
    qint64 m_lockedUntil = 0;
    QString m_message;
    std::function<qint64()> m_clock;
};

}  // namespace plainshell

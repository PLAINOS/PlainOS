// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include <QDBusAbstractAdaptor>
#include <QStringList>
#include <QVariantMap>

namespace plainshell {

class NotificationCenter;

// Implémentation de org.freedesktop.Notifications sur le bus de session.
// Capacités annoncées : corps uniquement (pas d'actions ni de markup).
class NotificationService : public QDBusAbstractAdaptor
{
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "org.freedesktop.Notifications")

public:
    static constexpr const char *kServicePath = "/org/freedesktop/Notifications";
    static constexpr const char *kServiceName = "org.freedesktop.Notifications";

    explicit NotificationService(NotificationCenter *center);

    // Retourne false si le nom est déjà pris (autre démon de notifications).
    bool registerOnSessionBus();

public Q_SLOTS:
    QStringList GetCapabilities();
    uint Notify(const QString &app_name, uint replaces_id, const QString &app_icon,
                const QString &summary, const QString &body, const QStringList &actions,
                const QVariantMap &hints, int expire_timeout);
    void CloseNotification(uint id);
    void GetServerInformation(QString &name, QString &vendor, QString &version, QString &spec_version);

Q_SIGNALS:
    void NotificationClosed(uint id, uint reason);

private:
    NotificationCenter *m_center;
};

}  // namespace plainshell

// SPDX-License-Identifier: GPL-3.0-or-later
#include "NotificationService.h"

#include "Notifications.h"

#include <QDBusConnection>

namespace plainshell {

NotificationService::NotificationService(NotificationCenter *center)
    : QDBusAbstractAdaptor(center)
    , m_center(center)
{
    connect(center, &NotificationCenter::closed, this,
            [this](uint id, uint reason) { emit NotificationClosed(id, reason); });
}

bool NotificationService::registerOnSessionBus()
{
    QDBusConnection bus = QDBusConnection::sessionBus();
    if (!bus.isConnected())
        return false;
    if (!bus.registerService(QLatin1String(kServiceName)))
        return false;
    return bus.registerObject(QLatin1String(kServicePath), m_center);
}

QStringList NotificationService::GetCapabilities()
{
    return {QStringLiteral("body")};
}

uint NotificationService::Notify(const QString &app_name, uint replaces_id, const QString &app_icon,
                                 const QString &summary, const QString &body, const QStringList &actions,
                                 const QVariantMap &hints, int expire_timeout)
{
    Q_UNUSED(app_icon);
    Q_UNUSED(actions);  // Les actions ne sont pas proposées : elles seraient des boutons non fiables.
    const int urgency = hints.value(QStringLiteral("urgency"), 1).toInt();
    return m_center->add(app_name, replaces_id, summary, body, expire_timeout, urgency);
}

void NotificationService::CloseNotification(uint id)
{
    // Motif 3 : fermée par un appel explicite.
    m_center->dismiss(id);
}

void NotificationService::GetServerInformation(QString &name, QString &vendor, QString &version,
                                               QString &spec_version)
{
    name = QStringLiteral("Plain Shell");
    vendor = QStringLiteral("PlainOS");
    version = QStringLiteral("0.1.0");
    spec_version = QStringLiteral("1.2");
}

}  // namespace plainshell

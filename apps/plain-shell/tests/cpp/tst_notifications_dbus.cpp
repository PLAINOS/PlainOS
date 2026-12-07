// SPDX-License-Identifier: GPL-3.0-or-later
// Exécuté sous dbus-run-session : bus de session réel, sans démon de bureau.
#include "NotificationService.h"
#include "Notifications.h"

#include <QDBusConnection>
#include <QDBusMessage>
#include <QDBusInterface>
#include <QDBusReply>
#include <QSignalSpy>
#include <QTest>

using namespace plainshell;

class TstNotificationsDBus : public QObject
{
    Q_OBJECT

private slots:
    void serviceAnswersOverSessionBus()
    {
        QDBusConnection bus = QDBusConnection::sessionBus();
        QVERIFY(bus.isConnected());

        NotificationCenter center;
        NotificationService service(&center);
        QVERIFY2(service.registerOnSessionBus(), "org.freedesktop.Notifications non enregistré");

        QDBusInterface client(QLatin1String(NotificationService::kServiceName),
                              QLatin1String(NotificationService::kServicePath),
                              QLatin1String("org.freedesktop.Notifications"), bus);
        QVERIFY(client.isValid());

        QDBusReply<QStringList> caps = client.call(QStringLiteral("GetCapabilities"));
        QVERIFY(caps.isValid());
        QVERIFY(caps.value().contains(QStringLiteral("body")));
        QVERIFY(!caps.value().contains(QStringLiteral("actions")));

        QVariantMap hints;
        hints.insert(QStringLiteral("urgency"), QVariant::fromValue(static_cast<uchar>(1)));
        QDBusReply<uint> reply = client.call(QStringLiteral("Notify"), QStringLiteral("Plain Store"), 0u,
                                             QString(), QStringLiteral("Mise à jour"),
                                             QStringLiteral("<b>3</b> paquets"), QStringList(), hints, 0);
        QVERIFY(reply.isValid());
        QVERIFY(reply.value() > 0);
        QCOMPARE(center.count(), 1);
        QCOMPARE(center.data(center.index(0), NotificationCenter::BodyRole).toString(), QStringLiteral("3 paquets"));
        QCOMPARE(center.data(center.index(0), NotificationCenter::AppRole).toString(), QStringLiteral("Plain Store"));

        QSignalSpy closed(&service, SIGNAL(NotificationClosed(uint,uint)));
        client.call(QStringLiteral("CloseNotification"), reply.value());
        QCOMPARE(center.count(), 0);
        QTRY_COMPARE(closed.count(), 1);
        QCOMPARE(closed.at(0).at(0).toUInt(), reply.value());
        QCOMPARE(closed.at(0).at(1).toUInt(), 2u);
    }

    void serverInformationIsPlainShell()
    {
        QDBusConnection bus = QDBusConnection::sessionBus();
        QVERIFY(bus.isConnected());
        NotificationCenter center;
        NotificationService service(&center);
        QVERIFY(service.registerOnSessionBus());

        QDBusMessage call = QDBusMessage::createMethodCall(
            QLatin1String(NotificationService::kServiceName), QLatin1String(NotificationService::kServicePath),
            QLatin1String("org.freedesktop.Notifications"), QStringLiteral("GetServerInformation"));
        const QDBusMessage reply = bus.call(call, QDBus::Block, 5000);
        QCOMPARE(reply.type(), QDBusMessage::ReplyMessage);
        QCOMPARE(reply.arguments().size(), 4);
        QCOMPARE(reply.arguments().at(0).toString(), QStringLiteral("Plain Shell"));
        QCOMPARE(reply.arguments().at(1).toString(), QStringLiteral("PlainOS"));
        QCOMPARE(reply.arguments().at(3).toString(), QStringLiteral("1.2"));
    }
};

QTEST_GUILESS_MAIN(TstNotificationsDBus)
#include "tst_notifications_dbus.moc"

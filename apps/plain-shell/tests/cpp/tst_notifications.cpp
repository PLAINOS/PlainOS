// SPDX-License-Identifier: GPL-3.0-or-later
#include "Notifications.h"

#include <QSignalSpy>
#include <QTest>

using namespace plainshell;

class TstNotifications : public QObject
{
    Q_OBJECT

private:
    static qint64 fakeNow;

    static int rowOf(const NotificationCenter &center, uint id)
    {
        for (int row = 0; row < center.rowCount(); ++row) {
            if (center.data(center.index(row), NotificationCenter::IdRole).toUInt() == id)
                return row;
        }
        return -1;
    }

private slots:
    void init() { fakeNow = 1000000; }

    void addInsertsNewestFirstAndReturnsIds()
    {
        NotificationCenter center;
        center.setClock([] { return fakeNow; });
        const uint a = center.add(QStringLiteral("App"), 0, QStringLiteral("Un"), QStringLiteral("corps"), -1, 1);
        const uint b = center.add(QStringLiteral("App"), 0, QStringLiteral("Deux"), QStringLiteral("corps"), -1, 1);
        QVERIFY(a != b);
        QCOMPARE(center.count(), 2);
        QCOMPARE(center.data(center.index(0), NotificationCenter::IdRole).toUInt(), b);
    }

    void replacesInPlaceKeepingId()
    {
        NotificationCenter center;
        center.setClock([] { return fakeNow; });
        const uint id = center.add(QStringLiteral("App"), 0, QStringLiteral("Télécharge"), QStringLiteral("0 %"), 0, 1);
        const uint same = center.add(QStringLiteral("App"), id, QStringLiteral("Télécharge"), QStringLiteral("50 %"), 0, 1);
        QCOMPARE(same, id);
        QCOMPARE(center.count(), 1);
        QCOMPARE(center.data(center.index(0), NotificationCenter::BodyRole).toString(), QStringLiteral("50 %"));
    }

    void stripsMarkupFromUntrustedText()
    {
        NotificationCenter center;
        center.setClock([] { return fakeNow; });
        center.add(QStringLiteral("<i>App</i>"), 0, QStringLiteral("<a href='x'>Titre</a>"),
                   QStringLiteral("<img src=x onerror=alert(1)>Corps"), 0, 1);
        QCOMPARE(center.data(center.index(0), NotificationCenter::SummaryRole).toString(), QStringLiteral("Titre"));
        QCOMPARE(center.data(center.index(0), NotificationCenter::BodyRole).toString(), QStringLiteral("Corps"));
        QCOMPARE(center.data(center.index(0), NotificationCenter::AppRole).toString(), QStringLiteral("App"));
    }

    void expiresDefaultTimeoutButNotPersistent()
    {
        NotificationCenter center;
        center.setClock([] { return fakeNow; });
        QSignalSpy closedSpy(&center, &NotificationCenter::closed);
        center.add(QStringLiteral("App"), 0, QStringLiteral("court"), QString(), -1, 1);
        center.add(QStringLiteral("App"), 0, QStringLiteral("persistante"), QString(), 0, 1);

        center.expire(fakeNow + NotificationCenter::kDefaultTimeoutMs - 1);
        QCOMPARE(center.count(), 2);
        center.expire(fakeNow + NotificationCenter::kDefaultTimeoutMs);
        QCOMPARE(center.count(), 1);
        QCOMPARE(center.data(center.index(0), NotificationCenter::SummaryRole).toString(), QStringLiteral("persistante"));
        QCOMPARE(closedSpy.count(), 1);
        QCOMPARE(closedSpy.at(0).at(1).toUInt(), 1u);  // motif : expirée
    }

    void criticalNeverExpires()
    {
        NotificationCenter center;
        center.setClock([] { return fakeNow; });
        center.add(QStringLiteral("App"), 0, QStringLiteral("Critique"), QString(), 1000,
                   NotificationCenter::kCriticalUrgency);
        center.expire(fakeNow + 3600000);
        QCOMPARE(center.count(), 1);
    }

    void dismissEmitsUserReason()
    {
        NotificationCenter center;
        center.setClock([] { return fakeNow; });
        QSignalSpy closedSpy(&center, &NotificationCenter::closed);
        const uint id = center.add(QStringLiteral("App"), 0, QStringLiteral("x"), QString(), 0, 1);
        center.dismiss(id);
        QCOMPARE(center.count(), 0);
        QCOMPARE(closedSpy.count(), 1);
        QCOMPARE(closedSpy.at(0).at(0).toUInt(), id);
        QCOMPARE(closedSpy.at(0).at(1).toUInt(), 2u);
        center.dismiss(id);  // idempotent
        QCOMPARE(closedSpy.count(), 1);
    }

    void capacityEvictsOldestNonCritical()
    {
        NotificationCenter center(nullptr, 3);
        center.setClock([] { return fakeNow; });
        const uint critical = center.add(QStringLiteral("App"), 0, QStringLiteral("crit"), QString(), 0,
                                         NotificationCenter::kCriticalUrgency);
        const uint first = center.add(QStringLiteral("App"), 0, QStringLiteral("1"), QString(), 0, 1);
        center.add(QStringLiteral("App"), 0, QStringLiteral("2"), QString(), 0, 1);
        center.add(QStringLiteral("App"), 0, QStringLiteral("3"), QString(), 0, 1);
        QCOMPARE(center.count(), 3);
        QVERIFY(rowOf(center, critical) >= 0);
        QCOMPARE(rowOf(center, first), -1);
    }

    void clearRemovesEverything()
    {
        NotificationCenter center;
        center.setClock([] { return fakeNow; });
        center.add(QStringLiteral("App"), 0, QStringLiteral("a"), QString(), 0, 1);
        center.add(QStringLiteral("App"), 0, QStringLiteral("b"), QString(), 0, 1);
        center.clear();
        QCOMPARE(center.count(), 0);
    }
};

qint64 TstNotifications::fakeNow = 0;

QTEST_GUILESS_MAIN(TstNotifications)
#include "tst_notifications.moc"

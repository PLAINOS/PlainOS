// SPDX-License-Identifier: GPL-3.0-or-later
#include "Notifications.h"

#include "TextUtils.h"

#include <QDateTime>

namespace plainshell {

NotificationCenter::NotificationCenter(QObject *parent, int maxItems)
    : QAbstractListModel(parent)
    , m_maxItems(maxItems > 0 ? maxItems : 50)
{
    m_timer.setInterval(250);
    connect(&m_timer, &QTimer::timeout, this, [this] { expire(now()); });
    m_timer.start();
}

void NotificationCenter::setClock(std::function<qint64()> clock)
{
    m_clock = std::move(clock);
}

qint64 NotificationCenter::now() const
{
    return m_clock ? m_clock() : QDateTime::currentMSecsSinceEpoch();
}

uint NotificationCenter::add(const QString &app, uint replacesId, const QString &summary,
                             const QString &body, int expireMs, int urgency)
{
    const qint64 current = now();
    const QString cleanSummary = text::stripMarkup(summary, 160);
    const QString cleanBody = text::stripMarkup(body, 500);
    const QString cleanApp = text::stripMarkup(app, 64);

    // Une critique reste à l'écran jusqu'à révocation ; expireMs == 0 aussi.
    qint64 expiresAt = 0;
    if (urgency != kCriticalUrgency && expireMs != 0) {
        const int timeout = expireMs < 0 ? kDefaultTimeoutMs : expireMs;
        expiresAt = current + timeout;
    }

    const int existing = replacesId != 0 ? indexOfId(replacesId) : -1;
    if (existing >= 0) {
        Item &item = m_items[existing];
        item.app = cleanApp;
        item.summary = cleanSummary;
        item.body = cleanBody;
        item.urgency = urgency;
        item.received = current;
        item.expiresAt = expiresAt;
        emit dataChanged(index(existing), index(existing));
        return item.id;
    }

    if (m_items.size() >= m_maxItems) {
        // Les éléments sont du plus récent au plus ancien : on retire la plus ancienne non critique.
        for (int i = m_items.size() - 1; i >= 0; --i) {
            if (m_items.at(i).urgency != kCriticalUrgency) {
                removeAt(i, Undefined);
                break;
            }
        }
    }

    const uint id = m_nextId++;
    beginInsertRows(QModelIndex(), 0, 0);
    m_items.prepend(Item{id, cleanApp, cleanSummary, cleanBody, urgency, current, expiresAt});
    endInsertRows();
    emit countChanged();
    return id;
}

int NotificationCenter::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : static_cast<int>(m_items.size());
}

QVariant NotificationCenter::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_items.size())
        return {};
    const Item &item = m_items.at(index.row());
    switch (role) {
    case IdRole: return item.id;
    case AppRole: return item.app;
    case SummaryRole: return item.summary;
    case BodyRole: return item.body;
    case UrgencyRole: return item.urgency;
    case ReceivedRole: return item.received;
    default: return {};
    }
}

QHash<int, QByteArray> NotificationCenter::roleNames() const
{
    return {
        {IdRole, "notificationId"},
        {AppRole, "app"},
        {SummaryRole, "summary"},
        {BodyRole, "body"},
        {UrgencyRole, "urgency"},
        {ReceivedRole, "received"},
    };
}

int NotificationCenter::count() const
{
    return static_cast<int>(m_items.size());
}

int NotificationCenter::indexOfId(uint id) const
{
    for (int i = 0; i < m_items.size(); ++i) {
        if (m_items.at(i).id == id)
            return i;
    }
    return -1;
}

void NotificationCenter::removeAt(int index, uint reason)
{
    const uint id = m_items.at(index).id;
    beginRemoveRows(QModelIndex(), index, index);
    m_items.removeAt(index);
    endRemoveRows();
    emit countChanged();
    emit closed(id, reason);
}

void NotificationCenter::dismiss(uint id)
{
    const int index = indexOfId(id);
    if (index >= 0)
        removeAt(index, Dismissed);
}

void NotificationCenter::clear()
{
    while (!m_items.isEmpty())
        removeAt(m_items.size() - 1, Dismissed);
}

void NotificationCenter::expire(qint64 nowMs)
{
    for (int i = m_items.size() - 1; i >= 0; --i) {
        const qint64 expiresAt = m_items.at(i).expiresAt;
        if (expiresAt != 0 && expiresAt <= nowMs)
            removeAt(i, Expired);
    }
}

}  // namespace plainshell

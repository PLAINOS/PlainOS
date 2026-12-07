// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include <QAbstractListModel>
#include <QTimer>

#include <functional>

namespace plainshell {

// Centre de notifications : file en mémoire, expiration, révocation utilisateur.
// Indépendant de D-Bus pour pouvoir être testé seul.
class NotificationCenter : public QAbstractListModel
{
    Q_OBJECT
    Q_PROPERTY(int count READ count NOTIFY countChanged)

public:
    enum Roles {
        IdRole = Qt::UserRole + 1,
        AppRole,
        SummaryRole,
        BodyRole,
        UrgencyRole,
        ReceivedRole,
    };

    // Motifs de fermeture (spécification org.freedesktop.Notifications).
    enum CloseReason { Expired = 1, Dismissed = 2, ClosedByCall = 3, Undefined = 4 };

    static constexpr int kDefaultTimeoutMs = 5000;
    static constexpr int kCriticalUrgency = 2;

    explicit NotificationCenter(QObject *parent = nullptr, int maxItems = 50);

    // expireMs : -1 = délai par défaut, 0 = persistante. Retourne l'identifiant.
    uint add(const QString &app, uint replacesId, const QString &summary, const QString &body,
             int expireMs, int urgency);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;

    int count() const;
    Q_INVOKABLE void dismiss(uint id);
    Q_INVOKABLE void clear();
    // Retire les notifications expirées à l'instant nowMs (ms depuis l'époque).
    void expire(qint64 nowMs);

    // Horloge injectable pour les tests.
    void setClock(std::function<qint64()> clock);

signals:
    void countChanged();
    void closed(uint id, uint reason);

private:
    struct Item {
        uint id;
        QString app;
        QString summary;
        QString body;
        int urgency;
        qint64 received;
        qint64 expiresAt;  // 0 = persistante
    };

    int indexOfId(uint id) const;
    void removeAt(int index, uint reason);
    qint64 now() const;

    QList<Item> m_items;
    uint m_nextId = 1;
    int m_maxItems;
    QTimer m_timer;
    std::function<qint64()> m_clock;
};

}  // namespace plainshell

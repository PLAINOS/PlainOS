// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include "DesktopEntry.h"

#include <QAbstractListModel>
#include <QStringList>
#include <QVariantMap>

namespace plainshell {

// Liste des applications lançables, triée par nom. Lecture seule des fichiers
// .desktop ; le lancement passe par QProcess sans shell.
class AppCatalog : public QAbstractListModel
{
    Q_OBJECT
    Q_PROPERTY(int count READ count NOTIFY countChanged)

public:
    enum Roles {
        IdRole = Qt::UserRole + 1,
        NameRole,
        CommentRole,
        IconRole,
        CategoriesRole,
    };

    AppCatalog(QStringList directories, ParseContext context, QObject *parent = nullptr);

    // Répertoires XDG : ~/.local/share/applications, puis XDG_DATA_DIRS, Flatpak inclus.
    static QStringList defaultDirectories();

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;

    int count() const;
    const DesktopEntry *entry(int row) const;
    Q_INVOKABLE int indexForId(const QString &id) const;
    // { appId, name, icon, comment } pour la ligne donnée, ou une map vide.
    Q_INVOKABLE QVariantMap entryAt(int row) const;
    Q_INVOKABLE bool launch(int row);
    Q_INVOKABLE void reload();

signals:
    void countChanged();

private:
    void scan();

    QStringList m_directories;
    ParseContext m_context;
    QList<DesktopEntry> m_entries;
};

}  // namespace plainshell

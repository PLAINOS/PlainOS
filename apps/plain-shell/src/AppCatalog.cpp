// SPDX-License-Identifier: GPL-3.0-or-later
#include "AppCatalog.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QProcess>
#include <QSet>
#include <QStandardPaths>
#include <QtCore/qtenvironmentvariables.h>

namespace plainshell {

AppCatalog::AppCatalog(QStringList directories, ParseContext context, QObject *parent)
    : QAbstractListModel(parent)
    , m_directories(std::move(directories))
    , m_context(std::move(context))
{
    scan();
}

QStringList AppCatalog::defaultDirectories()
{
    QStringList dirs;
    dirs << QDir::homePath() + QStringLiteral("/.local/share/applications");
    dirs << QDir::homePath() + QStringLiteral("/.local/share/flatpak/exports/share/applications");

    const QString dataDirs = qEnvironmentVariable("XDG_DATA_DIRS", QStringLiteral("/usr/local/share:/usr/share"));
    for (const QString &base : dataDirs.split(QLatin1Char(':'), Qt::SkipEmptyParts))
        dirs << base + QStringLiteral("/applications");
    dirs << QStringLiteral("/var/lib/flatpak/exports/share/applications");
    return dirs;
}

void AppCatalog::scan()
{
    beginResetModel();
    m_entries.clear();
    QSet<QString> seen;
    for (const QString &dirPath : std::as_const(m_directories)) {
        const QDir dir(dirPath);
        if (!dir.exists())
            continue;
        const QStringList files = dir.entryList({QStringLiteral("*.desktop")}, QDir::Files | QDir::Readable, QDir::Name);
        for (const QString &fileName : files) {
            // Première occurrence gagne : un fichier utilisateur masque le système.
            if (seen.contains(fileName))
                continue;
            seen.insert(fileName);

            const QString path = dir.filePath(fileName);
            if (QFileInfo(path).isSymLink())
                continue;
            QFile file(path);
            if (!file.open(QIODevice::ReadOnly))
                continue;
            const QByteArray content = file.read(256 * 1024);
            if (const auto entry = parseDesktopEntry(content, fileName, m_context))
                m_entries.append(*entry);
        }
    }
    std::sort(m_entries.begin(), m_entries.end(), [](const DesktopEntry &a, const DesktopEntry &b) {
        return a.name.compare(b.name, Qt::CaseInsensitive) < 0;
    });
    endResetModel();
    emit countChanged();
}

int AppCatalog::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : static_cast<int>(m_entries.size());
}

QVariant AppCatalog::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_entries.size())
        return {};
    const DesktopEntry &e = m_entries.at(index.row());
    switch (role) {
    case IdRole: return e.id;
    case NameRole: return e.name;
    case CommentRole: return e.comment;
    case IconRole: return e.icon;
    case CategoriesRole: return e.categories;
    default: return {};
    }
}

QHash<int, QByteArray> AppCatalog::roleNames() const
{
    return {
        {IdRole, "appId"},
        {NameRole, "name"},
        {CommentRole, "comment"},
        {IconRole, "icon"},
        {CategoriesRole, "categories"},
    };
}

int AppCatalog::count() const
{
    return static_cast<int>(m_entries.size());
}

const DesktopEntry *AppCatalog::entry(int row) const
{
    if (row < 0 || row >= m_entries.size())
        return nullptr;
    return &m_entries.at(row);
}

int AppCatalog::indexForId(const QString &id) const
{
    for (int i = 0; i < m_entries.size(); ++i) {
        if (m_entries.at(i).id == id)
            return i;
    }
    return -1;
}

QVariantMap AppCatalog::entryAt(int row) const
{
    const DesktopEntry *e = entry(row);
    if (!e)
        return {};
    return {
        {QStringLiteral("appId"), e->id},
        {QStringLiteral("name"), e->name},
        {QStringLiteral("icon"), e->icon},
        {QStringLiteral("comment"), e->comment},
    };
}

bool AppCatalog::launch(int row)
{
    const DesktopEntry *e = entry(row);
    if (!e || e->argv.isEmpty())
        return false;
    // Pas de shell : chaque argument est transmis tel quel au programme.
    return QProcess::startDetached(e->argv.constFirst(), e->argv.mid(1), QDir::homePath());
}

void AppCatalog::reload()
{
    scan();
}

}  // namespace plainshell

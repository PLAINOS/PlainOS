// SPDX-License-Identifier: GPL-3.0-or-later
#include "AppFilterModel.h"

#include "AppCatalog.h"
#include "TextUtils.h"

namespace plainshell {

AppFilterModel::AppFilterModel(AppCatalog *catalog, QObject *parent)
    : QSortFilterProxyModel(parent)
    , m_catalog(catalog)
{
    setSourceModel(catalog);
    setDynamicSortFilter(true);
}

QString AppFilterModel::filterText() const
{
    return m_text;
}

void AppFilterModel::setFilterText(const QString &text)
{
    if (text == m_text)
        return;
    m_text = text;
    m_folded = text::fold(text.trimmed());
    invalidateFilter();  // API Qt 6.8 (beginFilterChange est réservée à Qt 6.9+)
    emit filterTextChanged();
}

bool AppFilterModel::launch(int proxyRow)
{
    const QModelIndex proxyIndex = index(proxyRow, 0);
    if (!proxyIndex.isValid())
        return false;
    return m_catalog->launch(mapToSource(proxyIndex).row());
}

int AppFilterModel::firstVisibleRow() const
{
    return rowCount() > 0 ? 0 : -1;
}

bool AppFilterModel::filterAcceptsRow(int sourceRow, const QModelIndex &sourceParent) const
{
    if (m_folded.isEmpty())
        return true;
    const DesktopEntry *entry = m_catalog->entry(sourceRow);
    if (!entry)
        return false;
    Q_UNUSED(sourceParent);
    const QString haystack = text::fold(entry->name + QLatin1Char(' ') + entry->comment + QLatin1Char(' ')
                                        + entry->categories.join(QLatin1Char(' ')));
    // Chaque mot doit apparaître quelque part : « fichiers dolph » trouve Dolphin.
    const QStringList words = m_folded.split(QLatin1Char(' '), Qt::SkipEmptyParts);
    for (const QString &word : words) {
        if (!haystack.contains(word))
            return false;
    }
    return true;
}

}  // namespace plainshell

// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include <QSortFilterProxyModel>

namespace plainshell {

class AppCatalog;

// Filtre de recherche du lanceur : nom, description et catégories, sans accents
// et sans casse. Expose launch() pour lancer une ligne visible.
class AppFilterModel : public QSortFilterProxyModel
{
    Q_OBJECT
    Q_PROPERTY(QString filterText READ filterText WRITE setFilterText NOTIFY filterTextChanged)

public:
    explicit AppFilterModel(AppCatalog *catalog, QObject *parent = nullptr);

    QString filterText() const;
    void setFilterText(const QString &text);

    Q_INVOKABLE bool launch(int proxyRow);
    Q_INVOKABLE int firstVisibleRow() const;

signals:
    void filterTextChanged();

protected:
    bool filterAcceptsRow(int sourceRow, const QModelIndex &sourceParent) const override;

private:
    AppCatalog *m_catalog;
    QString m_text;
    QString m_folded;
};

}  // namespace plainshell

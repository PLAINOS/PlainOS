#pragma once
#include <QStringList>
#include <QVariantList>
#include <QVariantMap>
struct ProcessResult {
    bool ok = false;
    QString out, error;
    int code = -1;
};
ProcessResult readCommand(const QString &program, const QStringList &args, int timeout = 45000);
struct CatalogResult {
    QVariantList apps;
    QStringList warnings;
    QString repositories;
};
class Catalog {
  public:
    static CatalogResult load();
    static QVariantMap aptDetails(const QString &package);
    static QVariantMap parseDeb822(const QString &text);
    static QMap<QString, QString> installedPackages(const QString &text);
};

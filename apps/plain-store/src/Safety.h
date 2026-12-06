#pragma once
#include <QString>
#include <QVariantList>
namespace Safety {
bool packageName(const QString &s);
bool flatpakRef(const QString &s);
bool protectedPackage(const QString &s);
bool safeMedia(const QString &s);
QString fingerprint(const QVariantList &operations);
QString plainText(const QString &html);
} // namespace Safety

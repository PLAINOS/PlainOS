#pragma once
#include <QString>
#include <QVariantList>
#include <functional>
#include <memory>
// Keep GLib declarations out of Qt headers.
typedef struct _GCancellable GCancellable;
struct FlatpakResult {
    bool ok = false;
    bool prepared = false;
    QString error;
    QVariantList operations;
    QString permissions;
};
class FlatpakService {
  public:
    static std::shared_ptr<GCancellable> cancellable();
    static FlatpakResult transact(const QString &action, const QVariantMap &app,
                                  const QString &approvedFingerprint, GCancellable *cancel,
                                  std::function<void(int, QString)> progress);
    static QVariantMap details(const QVariantMap &app);
};

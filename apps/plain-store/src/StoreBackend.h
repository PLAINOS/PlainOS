#pragma once
#include "Catalog.h"
#include "FlatpakService.h"
#include <PackageKit/Transaction>
#include <QDateTime>
#include <QFutureWatcher>
#include <QObject>
#include <QPointer>
#include <QSettings>
class StoreBackend : public QObject {
    Q_OBJECT
    Q_PROPERTY(QVariantList apps READ apps NOTIFY appsChanged)
    Q_PROPERTY(QVariantList history READ history NOTIFY historyChanged)
    Q_PROPERTY(QVariantMap selected READ selected NOTIFY selectedChanged)
    Q_PROPERTY(QVariantMap pending READ pending NOTIFY pendingChanged)
    Q_PROPERTY(bool busy READ busy NOTIFY stateChanged)
    Q_PROPERTY(bool loading READ loading NOTIFY stateChanged)
    Q_PROPERTY(int progress READ progress NOTIFY stateChanged)
    Q_PROPERTY(QString status READ status NOTIFY stateChanged)
    Q_PROPERTY(QString error READ error NOTIFY stateChanged)
    Q_PROPERTY(QString output READ output NOTIFY stateChanged)
    Q_PROPERTY(QString repositories READ repositories NOTIFY stateChanged)
    Q_PROPERTY(int catalogCount READ catalogCount NOTIFY appsChanged)
    Q_PROPERTY(bool dark READ dark WRITE setDark NOTIFY settingsChanged)
    Q_PROPERTY(bool remoteImages READ remoteImages WRITE setRemoteImages NOTIFY settingsChanged)
  public:
    explicit StoreBackend(QObject *parent = nullptr);
    ~StoreBackend() override;
    QVariantList apps() const { return m_visible; }
    QVariantList history() const { return m_history; }
    QVariantMap selected() const { return m_selected; }
    QVariantMap pending() const { return m_pending; }
    bool busy() const { return m_busy; }
    bool loading() const { return m_loading; }
    int progress() const { return m_progress; }
    QString status() const { return m_status; }
    QString error() const { return m_error; }
    QString output() const { return m_output; }
    QString repositories() const { return m_repositories; }
    int catalogCount() const { return m_catalog.size(); }
    bool dark() const;
    void setDark(bool v);
    bool remoteImages() const;
    void setRemoteImages(bool v);
    Q_INVOKABLE void reload();
    Q_INVOKABLE void search(const QString &query, const QString &category = "",
                            const QString &mode = "home");
    Q_INVOKABLE void openApp(const QString &key);
    Q_INVOKABLE void prepare(const QString &action, const QString &key);
    Q_INVOKABLE void approve(const QString &token);
    Q_INVOKABLE void reject();
    Q_INVOKABLE void cancel();
    Q_INVOKABLE void scanUpdates();
    Q_INVOKABLE void requestRefresh();
    Q_INVOKABLE void requestFlathub();
    Q_INVOKABLE void clearHistory();
    Q_INVOKABLE void clearError();
    Q_INVOKABLE void pinToDock();
  Q_SIGNALS:
    void appsChanged();
    void historyChanged();
    void selectedChanged();
    void pendingChanged();
    void stateChanged();
    void settingsChanged();
    void transactionFinished(bool success);

  private:
    QVariantMap find(const QString &key) const;
    void fail(const QString &message);
    void setBusy(bool b, const QString &text = {});
    void publishPlan(const QVariantList &operations, const QString &permissions = {});
    void startApt(const QString &action, const QString &id, bool simulate);
    void startFlatpak(bool preview);
    void track(PackageKit::Transaction *tx, const QString &action, bool simulate);
    void complete(bool ok, const QString &error = {});
    void record(const QString &result);
    void runSettingsAction(const QString &kind);
    QVariantList m_catalog, m_visible, m_history, m_updates;
    QVariantMap m_selected, m_pending, m_target;
    QSettings m_settings;
    QString m_query, m_category, m_mode = "home", m_status, m_error, m_output, m_repositories,
                                 m_action, m_packageId;
    QString m_planFingerprint, m_journalId;
    bool m_busy = false, m_loading = false, m_hadError = false, m_revalidating = false;
    int m_progress = -1;
    QDateTime m_expiry;
    QPointer<PackageKit::Transaction> m_tx;
    QFutureWatcher<CatalogResult> m_catalogWatcher;
    QFutureWatcher<QVariantList> m_updatesWatcher;
    QFutureWatcher<ProcessResult> m_settingsWatcher;
    QFutureWatcher<QVariantMap> m_detailsWatcher;
    QFutureWatcher<FlatpakResult> m_flatpakWatcher;
    std::shared_ptr<GCancellable> m_cancel;
    QString m_detailKey;
    QVariantList m_currentOps;
};

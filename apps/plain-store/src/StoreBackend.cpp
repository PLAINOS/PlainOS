#include "StoreBackend.h"
#include "Safety.h"
#include <PackageKit/Daemon>
#include <QDBusInterface>
#include <QDir>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QLocale>
#include <QProcess>
#include <QRegularExpression>
#include <QSaveFile>
#include <QStandardPaths>
#include <QTimer>
#include <QUuid>
#include <QtConcurrent>
#include <gio/gio.h>
using T = PackageKit::Transaction;
namespace {
QString historyPath() {
    return QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation) + "/history.json";
}
QString actionName(const QString &s) {
    return s == "install"  ? QObject::tr("Install")
           : s == "remove" ? QObject::tr("Remove")
                           : QObject::tr("Update");
}
} // namespace
StoreBackend::StoreBackend(QObject *parent) : QObject(parent) {
    PackageKit::Daemon::setHints(QStringList{"interactive=true", "locale=" + QLocale().name()});
    connect(PackageKit::Daemon::global(), &PackageKit::Daemon::daemonQuit, this, [this] {
        if (m_busy && m_tx) {
            m_tx = nullptr;
            complete(
                false,
                tr("The package service disconnected. Check the system state before retrying."));
        }
    });
    QFile f(historyPath());
    if (f.open(QIODevice::ReadOnly))
        m_history = QJsonDocument::fromJson(f.read(1024 * 1024)).array().toVariantList();
    for (auto &row : m_history) {
        auto m = row.toMap();
        if (m["result"] == "started") {
            m["result"] = "interrupted";
            row = m;
        }
    }
    connect(&m_catalogWatcher, &QFutureWatcher<CatalogResult>::finished, this, [this] {
        auto r = m_catalogWatcher.result();
        m_catalog = r.apps;
        m_repositories = r.repositories;
        m_loading = false;
        m_status = tr("%1 catalog entries loaded").arg(m_catalog.size());
        if (!r.warnings.isEmpty())
            m_output = r.warnings.join('\n');
        search(m_query, m_category, m_mode);
        if (!m_selected.isEmpty())
            openApp(m_selected.value("key").toString());
        Q_EMIT stateChanged();
    });
    connect(&m_detailsWatcher, &QFutureWatcher<QVariantMap>::finished, this, [this] {
        if (m_selected.value("key") == m_detailKey) {
            auto details = m_detailsWatcher.result();
            // AppStream description is richer; keep it when present.
            if (!m_selected.value("description").toString().isEmpty())
                details.remove("description");
            for (auto i = details.cbegin(); i != details.cend(); ++i)
                m_selected[i.key()] = i.value();
            m_selected["detailsLoading"] = false;
            Q_EMIT selectedChanged();
        } else if (!m_selected.isEmpty()) {
            const QString key = m_selected.value("key").toString();
            QTimer::singleShot(0, this, [this, key] { openApp(key); });
        }
    });
    connect(&m_updatesWatcher, &QFutureWatcher<QVariantList>::finished, this, [this] {
        m_updates += m_updatesWatcher.result();
        setBusy(false, tr("Update check finished. Refresh metadata for the latest results."));
        search(m_query, m_category, m_mode);
    });
    connect(&m_settingsWatcher, &QFutureWatcher<ProcessResult>::finished, this, [this] {
        auto r = m_settingsWatcher.result();
        complete(r.ok, r.ok ? QString() : r.error);
    });
    if (!qEnvironmentVariableIsSet("PLAIN_STORE_NO_AUTOLOAD"))
        QTimer::singleShot(0, this, &StoreBackend::reload);
}
StoreBackend::~StoreBackend() {
    if (m_cancel)
        g_cancellable_cancel(m_cancel.get());
    m_flatpakWatcher.waitForFinished();
    m_catalogWatcher.waitForFinished();
    m_detailsWatcher.waitForFinished();
    m_updatesWatcher.waitForFinished();
    m_settingsWatcher.waitForFinished();
}
bool StoreBackend::dark() const { return m_settings.value("appearance/dark", true).toBool(); }
void StoreBackend::setDark(bool v) {
    m_settings.setValue("appearance/dark", v);
    Q_EMIT settingsChanged();
}
bool StoreBackend::remoteImages() const {
    return m_settings.value("privacy/remoteImages", false).toBool();
}
void StoreBackend::setRemoteImages(bool v) {
    m_settings.setValue("privacy/remoteImages", v);
    Q_EMIT settingsChanged();
}
void StoreBackend::setBusy(bool b, const QString &s) {
    m_busy = b;
    m_status = s;
    m_progress = -1;
    Q_EMIT stateChanged();
}
void StoreBackend::fail(const QString &message) {
    m_error = message;
    Q_EMIT stateChanged();
}
void StoreBackend::clearError() {
    m_error.clear();
    Q_EMIT stateChanged();
}
void StoreBackend::reload() {
    if (m_catalogWatcher.isRunning() || m_busy)
        return;
    m_loading = true;
    Q_EMIT stateChanged();
    m_catalogWatcher.setFuture(QtConcurrent::run(&Catalog::load));
}
QVariantMap StoreBackend::find(const QString &key) const {
    for (const auto &v : m_catalog)
        if (v.toMap().value("key") == key)
            return v.toMap();
    for (const auto &v : m_updates)
        if (v.toMap().value("key") == key)
            return v.toMap();
    return {};
}
void StoreBackend::search(const QString &query, const QString &category, const QString &mode) {
    m_query = query;
    m_category = category;
    m_mode = mode;
    m_visible.clear();
    const auto &source = mode == "updates" ? m_updates : m_catalog;
    QStringList terms = query.simplified().split(' ', Qt::SkipEmptyParts);
    const QStringList featured = {"firefox-esr", "vlc",      "gimp",          "libreoffice-writer",
                                  "inkscape",    "blender",  "org.kde.krita", "org.gnome.gedit",
                                  "kate",        "kdenlive", "keepassxc",     "thunderbird",
                                  "chromium",    "audacity", "krita"};
    for (const auto &v : source) {
        auto a = v.toMap();
        if (mode == "installed" && !a.value("installed").toBool())
            continue;
        if (!category.isEmpty() && !a.value("categories").toStringList().contains(category))
            continue;
        auto text = a.value("name").toString() + " " + a.value("summary").toString() + " " +
                    a.value("package").toString();
        bool match = true;
        for (const auto &term : terms)
            if (!text.contains(term, Qt::CaseInsensitive)) {
                match = false;
                break;
            }
        if (!match)
            continue;
        if (mode == "home" && query.isEmpty() && category.isEmpty() &&
            !featured.contains(a.value("package").toString()) &&
            !featured.contains(a.value("id").toString()))
            continue;
        if (mode == "recent" && a.value("releaseDate").toString().isEmpty())
            continue;
        m_visible << a;
    }
    std::stable_sort(m_visible.begin(), m_visible.end(),
                     [&mode](const QVariant &a, const QVariant &b) {
                         if (mode == "recent")
                             return a.toMap().value("releaseDate").toString() >
                                    b.toMap().value("releaseDate").toString();
                         return QString::localeAwareCompare(a.toMap().value("name").toString(),
                                                            b.toMap().value("name").toString()) < 0;
                     });
    Q_EMIT appsChanged();
}
void StoreBackend::openApp(const QString &key) {
    auto a = find(key);
    if (a.isEmpty())
        return;
    QVariantList sources;
    for (const auto &v : m_catalog) {
        auto b = v.toMap();
        if (b.value("id") == a.value("id") ||
            (!a.value("equivalence").toString().isEmpty() &&
             b.value("equivalence")
                     .toString()
                     .compare(a.value("equivalence").toString(), Qt::CaseInsensitive) == 0) ||
            b.value("name").toString().compare(a.value("name").toString(), Qt::CaseInsensitive) ==
                0)
            sources << QVariantMap{{"key", b.value("key")},
                                   {"label", b.value("format").toString() + " · " +
                                                 b.value("remote").toString() + " · " +
                                                 b.value("scope").toString()}};
    }
    if (sources.isEmpty())
        sources << QVariantMap{{"key", key}, {"label", a.value("format")}};
    a["sources"] = sources;
    a["detailsLoading"] = true;
    m_selected = a;
    Q_EMIT selectedChanged();
    // A details result is tied to its key. Never apply it to another open page.
    if (m_detailsWatcher.isRunning())
        return;
    m_detailKey = key;
    m_detailsWatcher.setFuture(QtConcurrent::run([a] {
        return a.value("format") == "Flatpak" ? FlatpakService::details(a)
                                              : Catalog::aptDetails(a.value("package").toString());
    }));
}
void StoreBackend::prepare(const QString &action, const QString &key) {
    if (m_busy || m_loading || !m_pending.isEmpty()) {
        return;
    }

    if (!QStringList{"install", "remove", "update"}.contains(action)) {
        fail(tr("Unsupported operation"));
        return;
    }
    m_target = find(key);
    if (m_target.isEmpty()) {
        fail(tr("This catalog entry no longer exists."));
        return;
    }
    m_action = action;
    m_revalidating = false;
    m_output.clear();
    m_error.clear();
    m_hadError = false;
    m_currentOps.clear();
    if (action == "remove" && !m_target.value("installed").toBool()) {
        fail(tr("This application is not installed."));
        return;
    }
    if (m_target.value("format") == "Flatpak") {
        setBusy(true, tr("Resolving Flatpak dependencies…"));
        startFlatpak(true);
        return;
    }
    auto pkg = m_target.value("package").toString();
    if (!Safety::packageName(pkg)) {
        fail(tr("Invalid package identifier."));
        return;
    }
    if (action == "remove") {
        auto essential =
            Catalog::aptDetails(pkg); // Read-only, fast metadata lookup before resolving.
        if (Safety::protectedPackage(pkg) || essential.value("essential").toBool()) {
            fail(tr("Removing a protected system component is not allowed."));
            return;
        }
    }
    setBusy(true, tr("Resolving the APT package…"));
    if (action == "update") {
        m_packageId = m_target.value("packageId").toString();
        if (m_packageId.isEmpty()) {
            setBusy(false);
            fail(tr("Check for updates first."));
            return;
        }
        startApt(action, m_packageId, true);
        return;
    }
    auto *tx = PackageKit::Daemon::resolve(
        pkg, (action == "remove" ? T::FilterInstalled : T::FilterNotInstalled) | T::FilterArch |
                 T::FilterNewest);
    m_tx = tx;
    auto idList = std::make_shared<QStringList>();
    connect(tx, &T::package, this,
            [idList](T::Info, const QString &id, const QString &) { idList->append(id); });
    connect(tx, &T::errorCode, this, [this](T::Error, const QString &e) {
        m_hadError = true;
        m_error = e;
    });
    connect(tx, &T::finished, this, [this, tx, idList, action](T::Exit e, uint) {
        if (m_tx == tx) {
            m_tx = nullptr;
        }
        tx->deleteLater();
        if (e != T::ExitSuccess || m_hadError || idList->isEmpty()) {
            complete(false,
                     m_error.isEmpty() ? tr("APT could not resolve this package.") : m_error);
            return;
        }
        m_packageId = idList->first();
        startApt(action, m_packageId, true);
    });
}
void StoreBackend::startApt(const QString &action, const QString &id, bool simulate) {
    T::TransactionFlags flags = T::TransactionFlagOnlyTrusted;
    if (simulate)
        flags |= T::TransactionFlagSimulate;
    T *tx = nullptr;
    m_currentOps.clear();
    m_hadError = false;
    if (action == "install")
        tx = PackageKit::Daemon::installPackage(id, flags);
    else if (action == "remove")
        tx = PackageKit::Daemon::removePackage(id, false, false, flags);
    else if (action == "update")
        tx = PackageKit::Daemon::updatePackage(id, flags);
    if (!tx) {
        complete(false, tr("PackageKit did not create a transaction."));
        return;
    }
    track(tx, action, simulate);
}
void StoreBackend::track(T *tx, const QString &action, bool simulate) {
    m_tx = tx;
    connect(tx, &T::percentageChanged, this, [this, tx] {
        m_progress = tx->percentage() <= 100 ? int(tx->percentage()) : -1;
        Q_EMIT stateChanged();
    });
    connect(tx, &T::statusChanged, this, [this, tx] {
        m_status = PackageKit::Daemon::enumToString<T>(tx->status(), "Status");
        Q_EMIT stateChanged();
    });
    connect(tx, &T::package, this, [this](T::Info info, const QString &id, const QString &summary) {
        QString a = info == T::InfoRemoving     ? "remove"
                    : info == T::InfoInstalling ? "install"
                    : info == T::InfoUpdating   ? "update"
                                                : "info";
        if (a != "info")
            m_currentOps << QVariantMap{{"id", id},
                                        {"name", PackageKit::Daemon::packageName(id)},
                                        {"version", PackageKit::Daemon::packageVersion(id)},
                                        {"action", a},
                                        {"summary", summary}};
        m_output += id + " — " + summary + "\n";
        Q_EMIT stateChanged();
    });
    connect(tx, &T::itemProgress, this, [this](const QString &id, T::Status, uint percentage) {
        m_status = id;
        m_progress = percentage <= 100 ? int(percentage) : -1;
        Q_EMIT stateChanged();
    });
    connect(tx, &T::errorCode, this, [this](T::Error, const QString &e) {
        m_hadError = true;
        m_error = e;
        Q_EMIT stateChanged();
    });
    connect(tx, &T::requireRestart, this, [this](T::Restart, const QString &id) {
        m_output += tr("Restart required: %1\n").arg(id);
        Q_EMIT stateChanged();
    });
    connect(tx, &T::finished, this, [this, tx, action, simulate](T::Exit exit, uint) {
        if (m_tx == tx) {
            m_tx = nullptr;
        }
        tx->deleteLater();
        if (exit != T::ExitSuccess || m_hadError) {
            complete(false,
                     m_error.isEmpty()
                         ? tr("Transaction failed or was cancelled (code %1).").arg(int(exit))
                         : m_error);
            return;
        }
        if (simulate) {
            // Refuse dependency removals and protected-package removal, even if the resolver
            // proposes them.
            for (const auto &v : m_currentOps) {
                auto op = v.toMap();
                auto name = op.value("name").toString();
                if (op.value("action") == "remove" &&
                    (action != "remove" || name != m_target.value("package").toString() ||
                     Safety::protectedPackage(name))) {
                    complete(false, tr("Unsafe removal proposed by APT: %1").arg(name));
                    return;
                }
            }
            if (m_currentOps.isEmpty()) {
                complete(false, tr("APT reported no changes to apply."));
                return;
            }
            if (m_revalidating) {
                m_revalidating = false;
                if (Safety::fingerprint(m_currentOps) != m_planFingerprint) {
                    complete(false, tr("The APT dependency plan changed. Review it again."));
                    return;
                }
                startApt(action, m_packageId, false);
                return;
            }
            publishPlan(m_currentOps);
            return;
        }
        complete(true);
    });
}
void StoreBackend::publishPlan(const QVariantList &operations, const QString &permissions) {
    m_planFingerprint = Safety::fingerprint(operations);
    m_expiry = QDateTime::currentDateTimeUtc().addSecs(120);
    m_pending = {{"token", QUuid::createUuid().toString(QUuid::WithoutBraces)},
                 {"title", actionName(m_action) + " · " + m_target.value("name").toString()},
                 {"action", m_action},
                 {"operations", operations},
                 {"permissions", permissions},
                 {"source", m_target.value("format")},
                 {"warning", tr("Review every dependency. Repository signatures do not certify the "
                                "publisher. Administrator authentication may be requested.")}};
    setBusy(false, tr("Waiting for your confirmation"));
    Q_EMIT pendingChanged();
}
void StoreBackend::approve(const QString &token) {
    if (m_busy || m_pending.isEmpty() || token.isEmpty() ||
        token != m_pending.value("token").toString())
        return;
    if (QDateTime::currentDateTimeUtc() > m_expiry) {
        reject();
        fail(tr("Confirmation expired. Resolve the operation again."));
        return;
    }
    m_pending.clear();
    Q_EMIT pendingChanged();
    m_journalId = QUuid::createUuid().toString();
    record("started");
    setBusy(true, tr("Applying the approved transaction…"));
    if (m_action == "refresh" || m_action == "flathub") {
        runSettingsAction(m_action);
        return;
    }
    if (m_target.value("format") == "Flatpak")
        startFlatpak(false);
    else {
        m_revalidating = true;
        startApt(m_action, m_packageId, true);
    }
}
void StoreBackend::reject() {
    if (m_busy)
        return;
    m_pending.clear();
    m_target.clear();
    m_action.clear();
    Q_EMIT pendingChanged();
    m_status = tr("Operation not authorized; nothing was installed.");
    Q_EMIT stateChanged();
}
void StoreBackend::cancel() {
    if (m_tx && m_tx->allowCancel())
        m_tx->cancel();
    else if (m_cancel)
        g_cancellable_cancel(m_cancel.get());
    else if (m_busy)
        fail(tr("The package manager cannot safely cancel this step. Wait for completion."));
}
void StoreBackend::startFlatpak(bool preview) {
    m_cancel = FlatpakService::cancellable();
    auto cancel = m_cancel;
    auto action = m_action;
    auto target = m_target;
    auto fingerprint = preview ? QString() : m_planFingerprint;
    auto progress = [self = QPointer<StoreBackend>(this)](int p, QString text) {
        if (self)
            QMetaObject::invokeMethod(
                self,
                [self, p, text] {
                    if (self) {
                        self->m_progress = p;
                        self->m_status = text;
                        Q_EMIT self->stateChanged();
                    }
                },
                Qt::QueuedConnection);
    };
    disconnect(&m_flatpakWatcher, nullptr, this, nullptr);
    connect(&m_flatpakWatcher, &QFutureWatcher<FlatpakResult>::finished, this, [this, preview] {
        auto r = m_flatpakWatcher.result();
        m_cancel.reset();
        if (!r.ok) {
            complete(false, r.error);
            return;
        }
        if (preview) {
            if (r.operations.isEmpty()) {
                complete(false, tr("Flatpak reported no changes to apply."));
                return;
            }
            publishPlan(r.operations, r.permissions);
        } else
            complete(true);
    });
    m_flatpakWatcher.setFuture(QtConcurrent::run([action, target, fingerprint, cancel, progress] {
        return FlatpakService::transact(action, target, fingerprint, cancel.get(), progress);
    }));
}
void StoreBackend::complete(bool ok, const QString &error) {
    if (!error.isEmpty())
        m_error = error;
    m_pending.clear();
    m_revalidating = false;
    Q_EMIT pendingChanged();
    if (!m_journalId.isEmpty()) {
        record(ok ? "success" : "failed");
        m_journalId.clear();
    }
    setBusy(false,
            ok ? tr("Operation completed successfully.") : tr("Operation did not complete."));
    Q_EMIT transactionFinished(ok);
    if (ok)
        reload();
}
void StoreBackend::record(const QString &result) {
    QVariantMap m = {{"id", m_journalId},
                     {"time", QDateTime::currentDateTimeUtc().toString(Qt::ISODate)},
                     {"action", m_action},
                     {"application", m_target.value("name")},
                     {"package", m_target.value("package")},
                     {"source", m_target.value("format")},
                     {"result", result},
                     {"error", result == "failed" ? m_error : QString()}};
    bool replaced = false;
    for (auto &v : m_history)
        if (v.toMap().value("id") == m_journalId) {
            v = m;
            replaced = true;
            break;
        }
    if (!replaced) {
        m_history.prepend(m);
    }
    while (m_history.size() > 300)
        m_history.removeLast();
    auto path = historyPath();
    QDir().mkpath(QFileInfo(path).absolutePath());
    QSaveFile f(path);
    if (f.open(QIODevice::WriteOnly)) {
        f.setPermissions(QFileDevice::ReadOwner | QFileDevice::WriteOwner);
        f.write(QJsonDocument(QJsonArray::fromVariantList(m_history)).toJson());
        if (!f.commit())
            fail(tr("Could not save operation history."));
    } else
        fail(tr("Could not open the history file."));
    Q_EMIT historyChanged();
}
void StoreBackend::clearHistory() {
    if (m_busy)
        return;
    m_history.clear();
    QFile::remove(historyPath());
    Q_EMIT historyChanged();
}
void StoreBackend::scanUpdates() {
    if (m_busy || m_loading || !m_pending.isEmpty()) {
        return;
    }
    setBusy(true, tr("Checking the locally known updates…"));
    m_updates.clear();
    m_error.clear();
    m_hadError = false;
    auto *tx = PackageKit::Daemon::getUpdates();
    m_tx = tx;
    connect(tx, &T::package, this, [this](T::Info, const QString &id, const QString &summary) {
        auto pkg = PackageKit::Daemon::packageName(id);
        m_updates << QVariantMap{{"key", "update:" + id},
                                 {"packageId", id},
                                 {"package", pkg},
                                 {"name", pkg},
                                 {"id", pkg},
                                 {"summary", summary},
                                 {"format", "APT / DEB"},
                                 {"version", PackageKit::Daemon::packageVersion(id)},
                                 {"installed", true},
                                 {"scope", "system"}};
    });
    connect(tx, &T::errorCode, this, [this](T::Error, const QString &e) {
        m_error = e;
        m_hadError = true;
    });
    connect(tx, &T::finished, this, [this, tx](T::Exit e, uint) {
        if (m_tx == tx) {
            m_tx = nullptr;
        }
        tx->deleteLater();
        if (e != T::ExitSuccess || m_hadError) {
            setBusy(false, tr("Update check failed."));
            return;
        }
        m_updatesWatcher.setFuture(QtConcurrent::run([] {
            QVariantList updates;
            for (const auto &scope : QStringList{"user", "system"}) {
                auto r = readCommand("/usr/bin/flatpak",
                                     {"remote-ls", "--" + scope, "--cached", "--updates",
                                      "--columns=application,ref,origin,name,version"});
                for (const auto &line : r.out.split('\n')) {
                    auto c = line.split('\t');
                    if (c.size() < 5 || !Safety::flatpakRef(c[1]))
                        continue;
                    updates << QVariantMap{
                        {"key", "flatpak-update:" + scope + ":" + c[2] + ":" + c[1]},
                        {"package", c[1]},
                        {"id", c[0]},
                        {"name", c[3]},
                        {"remote", c[2]},
                        {"scope", scope},
                        {"format", "Flatpak"},
                        {"version", c[4]},
                        {"installed", true},
                        {"updateAvailable", true}};
                }
            }
            return updates;
        }));
    });
}
void StoreBackend::requestRefresh() {
    if (m_busy || m_loading || !m_pending.isEmpty()) {
        return;
    }
    m_error.clear();
    m_output.clear();
    m_action = "refresh";
    m_target = {{"name", tr("Repository metadata")}, {"format", "APT + Flatpak"}};
    publishPlan({QVariantMap{{"action", "refresh"},
                             {"id", "APT metadata and already configured user Flatpak metadata"}}});
}
void StoreBackend::requestFlathub() {
    if (m_busy || m_loading || !m_pending.isEmpty()) {
        return;
    }
    m_error.clear();
    m_output.clear();
    m_action = "flathub";
    m_target = {{"name", "Flathub"}, {"format", "Flatpak user"}};
    publishPlan(
        {QVariantMap{{"action", "add-remote"},
                     {"id", "https://dl.flathub.org/repo/flathub.flatpakrepo"}}},
        tr("This adds Flathub for your user account and imports its repository key. It does not "
           "verify every application's publisher. No application will be installed."));
}
void StoreBackend::runSettingsAction(const QString &kind) {
    if (kind == "refresh") {
        auto *tx = PackageKit::Daemon::refreshCache(true);
        m_tx = tx;
        m_hadError = false;
        connect(tx, &T::percentageChanged, this, [this, tx] {
            m_progress = tx->percentage() <= 100 ? int(tx->percentage()) : -1;
            Q_EMIT stateChanged();
        });
        connect(tx, &T::errorCode, this, [this](T::Error, const QString &e) {
            m_error = e;
            m_hadError = true;
        });
        connect(tx, &T::finished, this, [this, tx](T::Exit e, uint) {
            if (m_tx == tx) {
                m_tx = nullptr;
            }
            tx->deleteLater();
            // Flatpak's CLI refreshes metadata only; it never deploys updates with --appstream.
            if (e != T::ExitSuccess || m_hadError) {
                complete(false, m_error);
                return;
            }
            m_settingsWatcher.setFuture(QtConcurrent::run([] {
                return readCommand("/usr/bin/flatpak",
                                   {"update", "--user", "--appstream", "--noninteractive"}, 120000);
            }));
        });
        return;
    }
    m_settingsWatcher.setFuture(QtConcurrent::run([] {
        return readCommand("/usr/bin/flatpak",
                           {"remote-add", "--user", "--if-not-exists", "flathub",
                            "https://dl.flathub.org/repo/flathub.flatpakrepo"},
                           120000);
    }));
}

void StoreBackend::pinToDock() {
    if (m_busy)
        return;
    if (!QFile::exists("/usr/share/applications/org.plainos.Store.desktop") &&
        !QFile::exists(QDir::homePath() + "/.local/share/applications/org.plainos.Store.desktop")) {
        fail(tr("Install the DEB package before pinning the application."));
        return;
    }
    // Existing panels are preserved. Never replace the user's layout.
    QDBusInterface plasma("org.kde.plasmashell", "/PlasmaShell", "org.kde.PlasmaShell",
                          QDBusConnection::sessionBus());
    auto result = plasma.call(
        "evaluateScript",
        QStringLiteral(
            "var added=false; panels().forEach(function(p){p.widgets().forEach(function(w){"
            "if(w.type==='org.kde.plasma.icontasks'){w.currentConfigGroup=['General'];"
            "var v=w.readConfig('launchers','').split(',');var "
            "id='applications:org.plainos.Store.desktop';"
            "if(v.indexOf(id)<0){v.push(id);w.writeConfig('launchers',v.filter(function(x){return "
            "x.length>0;}).join(','));}added=true;}});});"
            "print(added?'PLAIN_STORE_PINNED':'PLAIN_STORE_NO_DOCK');"));
    if (result.type() == QDBusMessage::ErrorMessage)
        fail(tr("Could not pin Plain Store: %1").arg(result.errorMessage()));
    else if (result.arguments().isEmpty() ||
             !result.arguments().first().toString().contains("PLAIN_STORE_PINNED")) {
        fail(tr("No compatible Plasma dock was found. No layout was changed."));
    } else {
        m_status = tr("Plain Store was added to the existing Plasma dock.");
        Q_EMIT stateChanged();
    }
}

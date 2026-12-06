#include "FlatpakService.h"
#include "Catalog.h"
#include "Safety.h"
#include <QByteArray>
#include <flatpak.h>
namespace {
struct Context {
    FlatpakResult result;
    QString approved;
    std::function<void(int, QString)> progress;
};
QString takeError(GError *e) {
    QString s = e ? QString::fromUtf8(e->message) : QStringLiteral("Flatpak operation failed");
    if (e)
        g_error_free(e);
    return s;
}
QString str(const char *s) { return QString::fromUtf8(s ? s : ""); }
gboolean ready(FlatpakTransaction *tx, gpointer data) {
    auto &c = *static_cast<Context *>(data);
    auto *ops = flatpak_transaction_get_operations(tx);
    for (auto *i = ops; i; i = i->next) {
        auto *op = FLATPAK_TRANSACTION_OPERATION(i->data);
        auto type = flatpak_transaction_operation_get_operation_type(op);
        c.result.operations << QVariantMap{
            {"id", str(flatpak_transaction_operation_get_ref(op))},
            {"remote", str(flatpak_transaction_operation_get_remote(op))},
            {"commit", str(flatpak_transaction_operation_get_commit(op))},
            {"action", type == FLATPAK_TRANSACTION_OPERATION_INSTALL     ? "install"
                       : type == FLATPAK_TRANSACTION_OPERATION_UNINSTALL ? "remove"
                                                                         : "update"},
            {"downloadBytes",
             QVariant::fromValue<qulonglong>(flatpak_transaction_operation_get_download_size(op))},
            {"installedBytes", QVariant::fromValue<qulonglong>(
                                   flatpak_transaction_operation_get_installed_size(op))}};
        GKeyFile *meta = flatpak_transaction_operation_get_metadata(op);
        if (meta) {
            gsize n = 0;
            gchar *text = g_key_file_to_data(meta, &n, nullptr);
            c.result.permissions += QString::fromUtf8(text, n) + "\n";
            g_free(text);
        }
    }
    g_list_free(ops);
    // Every remote used by a dependency must already exist and verify signatures.
    auto *inst = flatpak_transaction_get_installation(tx);
    for (const auto &op : c.result.operations) {
        auto m = op.toMap();
        auto name = m["remote"].toString();
        if (m["action"] == "remove")
            continue;
        if (name.isEmpty()) {
            c.result.error = "Flatpak did not identify a signed remote for an operation";
            return FALSE;
        }
        GError *e = nullptr;
        auto *remote =
            flatpak_installation_get_remote_by_name(inst, name.toUtf8().constData(), nullptr, &e);
        bool trusted =
            remote && flatpak_remote_get_gpg_verify(remote) && !flatpak_remote_get_disabled(remote);
        if (remote) {
            g_object_unref(remote);
        }
        if (e) {
            g_error_free(e);
        }
        if (!trusted) {
            c.result.error =
                "A Flatpak remote is disabled or signature verification is not enabled: " + name;
            return FALSE;
        }
    }
    c.result.prepared = true;
    if (c.approved.isEmpty())
        return FALSE; // Real dependency resolution, NO deployment.
    if (Safety::fingerprint(c.result.operations) != c.approved) {
        c.result.error = "The Flatpak plan changed. Review it again.";
        return FALSE;
    }
    return TRUE;
}
void progressChanged(FlatpakTransactionProgress *p, gpointer data) {
    auto &c = *static_cast<Context *>(data);
    c.progress(flatpak_transaction_progress_get_is_estimating(p)
                   ? -1
                   : flatpak_transaction_progress_get_progress(p),
               str(flatpak_transaction_progress_get_status(p)));
}
void newOperation(FlatpakTransaction *, FlatpakTransactionOperation *,
                  FlatpakTransactionProgress *p, gpointer data) {
    g_signal_connect(p, "changed", G_CALLBACK(progressChanged), data);
}
gboolean noRemote(FlatpakTransaction *, gint, const char *, const char *, gpointer) {
    return FALSE;
}
gboolean opError(FlatpakTransaction *, FlatpakTransactionOperation *, GError *e, guint,
                 gpointer data) {
    static_cast<Context *>(data)->result.error = str(e ? e->message : "Flatpak operation error");
    return FALSE;
}
} // namespace
std::shared_ptr<GCancellable> FlatpakService::cancellable() {
    return {g_cancellable_new(), [](GCancellable *p) { g_object_unref(p); }};
}
FlatpakResult FlatpakService::transact(const QString &action, const QVariantMap &app,
                                       const QString &approvedFingerprint, GCancellable *cancel,
                                       std::function<void(int, QString)> progress) {
    Context c;
    if (!QStringList{"install", "remove", "update"}.contains(action)) {
        c.result.error = "Invalid Flatpak operation";
        return c.result;
    }
    c.approved = approvedFingerprint;
    c.progress = std::move(progress);
    if (!QStringList{"user", "system"}.contains(app.value("scope").toString())) {
        c.result.error = "Invalid Flatpak installation scope";
        return c.result;
    }
    auto ref = app.value("package").toString();
    if (!Safety::flatpakRef(ref)) {
        c.result.error = "Invalid Flatpak ref";
        return c.result;
    }
    GError *err = nullptr;
    auto *inst = app.value("scope") == "user" ? flatpak_installation_new_user(cancel, &err)
                                              : flatpak_installation_new_system(cancel, &err);
    if (!inst) {
        c.result.error = takeError(err);
        return c.result;
    }
    auto *tx = flatpak_transaction_new_for_installation(inst, cancel, &err);
    g_object_unref(inst);
    if (!tx) {
        c.result.error = takeError(err);
        return c.result;
    }
    flatpak_transaction_set_no_interaction(tx, TRUE);
    g_signal_connect(tx, "ready", G_CALLBACK(ready), &c);
    g_signal_connect(tx, "add-new-remote", G_CALLBACK(noRemote), &c);
    g_signal_connect(tx, "new-operation", G_CALLBACK(newOperation), &c);
    g_signal_connect(tx, "operation-error", G_CALLBACK(opError), &c);
    bool added = false;
    auto rb = ref.toUtf8(), remote = app.value("remote").toString().toUtf8();
    if (action == "install")
        added =
            flatpak_transaction_add_install(tx, remote.constData(), rb.constData(), nullptr, &err);
    else if (action == "remove")
        added = flatpak_transaction_add_uninstall(tx, rb.constData(), &err);
    else if (action == "update")
        added = flatpak_transaction_add_update(tx, rb.constData(), nullptr, nullptr, &err);
    if (added)
        c.result.ok = flatpak_transaction_run(tx, cancel, &err);
    if (err) {
        if (!(c.approved.isEmpty() && c.result.prepared) && c.result.error.isEmpty())
            c.result.error = QString::fromUtf8(err->message);
        g_error_free(err);
    }
    if (c.approved.isEmpty() && c.result.prepared && c.result.error.isEmpty())
        c.result.ok = true;
    g_object_unref(tx);
    return c.result;
}
QVariantMap FlatpakService::details(const QVariantMap &a) {
    QString scope = "--" + a.value("scope").toString(), ref = a.value("package").toString();
    if (!Safety::flatpakRef(ref))
        return {{"error", "Invalid Flatpak ref"}};
    auto meta =
        readCommand("/usr/bin/flatpak", a.value("installed").toBool()
                                            ? QStringList{"info", scope, "--show-metadata", ref}
                                            : QStringList{"remote-info", scope, "--show-metadata",
                                                          a.value("remote").toString(), ref});
    return {{"permissions", meta.out}, {"error", meta.ok ? QString() : meta.error}};
}

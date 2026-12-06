#include "Catalog.h"
#include "StoreBackend.h"
#include <PackageKit/Daemon>
#include <QCoreApplication>
#include <QDebug>
#include <QJsonArray>
#include <QJsonDocument>
#include <QTimer>
int main(int argc, char **argv) {
    QCoreApplication app(argc, argv);
    app.setOrganizationName("PlainOS-tests");
    app.setApplicationName("StoreIntegration");
    const bool mutate = app.arguments().contains("--confirm-hello-cycle");
    qputenv("PLAIN_STORE_NO_AUTOLOAD", "1");
    StoreBackend backend;
    int step = 0;
    QTimer watchdog;
    watchdog.setSingleShot(true);
    watchdog.start(150000);
    QObject::connect(&watchdog, &QTimer::timeout, &app, [&] {
        qCritical() << "Timed out" << backend.error();
        app.exit(5);
    });
    QObject::connect(&backend, &StoreBackend::appsChanged, &app, [&] {
        if (step == 2 && !backend.loading()) {
            step = 3;
            backend.prepare("remove", "apt:hello");
            return;
        }
        if (step != 0 || backend.loading())
            return;
        step = 1;
        qInfo() << "Actual catalog entries:" << backend.catalogCount();
        if (backend.catalogCount() < 10) {
            app.exit(2);
            return;
        }
        backend.search("hello", "", "catalog");
        bool found = false;
        for (auto &v : backend.apps())
            if (v.toMap()["key"] == "apt:hello")
                found = true;
        if (!found) {
            qCritical() << "hello not found";
            app.exit(3);
            return;
        }
        backend.prepare("install", "apt:hello");
    });
    QObject::connect(&backend, &StoreBackend::pendingChanged, &app, [&] {
        if (backend.pending().isEmpty())
            return;
        qInfo().noquote() << "REAL RESOLVER PLAN:" << backend.pending();
        if (!mutate) {
            backend.reject();
            qInfo() << "PASS: real catalog, search, APT simulation, rejection (no install)";
            app.exit(0);
            return;
        }
        for (const auto &op : backend.pending()["operations"].toList()) {
            if (PackageKit::Daemon::packageName(op.toMap()["id"].toString()) != "hello") {
                qCritical() << "Refusing an integration plan that changes anything except hello";
                backend.reject();
                app.exit(9);
                return;
            }
        }
        const auto action = backend.pending()["action"].toString();
        if ((step == 1 && action == "install") || (step == 3 && action == "remove")) {
            backend.approve(backend.pending()["token"].toString());
        }
    });
    QObject::connect(&backend, &StoreBackend::transactionFinished, &app, [&](bool ok) {
        qInfo() << "Transaction finished:" << ok << backend.error();
        if (!ok) {
            app.exit(4);
            return;
        }
        if (step == 1) {
            auto r = readCommand("/usr/bin/dpkg-query", {"-W", "-f=${Status}", "hello"});
            if (!r.out.contains("install ok installed")) {
                app.exit(6);
                return;
            }
            step = 2;
            // The catalog reload after transactionFinished rechecks dpkg before removal.
        } else if (step == 3) {
            auto r = readCommand("/usr/bin/dpkg-query", {"-W", "-f=${Status}", "hello"});
            if (r.out.contains("install ok installed")) {
                app.exit(7);
                return;
            }
            qInfo() << "PASS: real install and removal confirmed independently by dpkg-query";
            app.exit(0);
        }
    });
    if (mutate) {
        auto r = readCommand("/usr/bin/dpkg-query", {"-W", "-f=${Status}", "hello"});
        if (r.out.contains("install ok installed")) {
            qCritical() << "Refusing: hello existed before test";
            return 8;
        }
    }
    if (app.arguments().contains("--updates-only")) {
        QObject::disconnect(&backend, &StoreBackend::appsChanged, nullptr, nullptr);
        QObject::connect(
            &backend, &StoreBackend::stateChanged, &app, [&, seenBusy = false]() mutable {
                if (backend.busy()) {
                    seenBusy = true;
                    return;
                }
                if (!seenBusy)
                    return;
                backend.search("", "", "updates");
                qInfo() << "Real available updates:" << backend.apps().size();
                qInfo().noquote()
                    << QJsonDocument(QJsonArray::fromVariantList(backend.apps())).toJson();
                app.exit(backend.error().isEmpty() ? 0 : 1);
            });
        QTimer::singleShot(0, &backend, &StoreBackend::scanUpdates);
    } else
        backend.reload();
    return app.exec();
}

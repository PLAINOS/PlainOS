#include "IconProvider.h"
#include "StoreBackend.h"
#include <QCommandLineParser>
#include <QGuiApplication>
#include <QLocale>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickStyle>
#include <QQuickWindow>
#include <QTimer>
#include <QTranslator>
#include <unistd.h>
int main(int argc, char **argv) {
    QGuiApplication app(argc, argv);
    app.setOrganizationName("PlainOS");
    app.setApplicationName("Plain Store");
    app.setApplicationVersion("0.3.0");
    QCommandLineParser p;
    p.setApplicationDescription("Native Debian application store");
    p.addHelpOption();
    p.addVersionOption();
    p.addOption({"smoke-test", "Load all native QML pages and exit without mutations"});
    p.addOption({"language", "Interface language (en or fr)", "language",
                 QLocale::system().language() == QLocale::French ? "fr" : "en"});
    p.addOption({"preview-install", "Open an install plan without authorizing it", "key"});
    p.addOption({"show-package", "Open an existing catalog key (read only)", "key"});
    p.addOption({"screenshot", "Save an actual native window screenshot and exit", "path"});
    p.process(app);
    if (geteuid() == 0) {
        qCritical("Do not run the graphical store as root. PackageKit handles administrator "
                  "authorization.");
        return 2;
    }
    QLocale::setDefault(QLocale(p.value("language") == "fr" ? "fr_FR" : "en_US"));
    app.setDesktopFileName("org.plainos.Store");
    app.setWindowIcon(QIcon(":/assets/plain-store.svg"));
    QQuickStyle::setStyle("Basic");
    QTranslator designTr;
    if (p.value("language") == "fr" && designTr.load(":/i18n/design_fr.qm"))
        app.installTranslator(&designTr);
    QTranslator tr;
    if (p.value("language") == "fr" && tr.load(":/i18n/plain-store_fr.qm"))
        app.installTranslator(&tr);
    StoreBackend store;
    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("store", &store);
    engine.addImageProvider("apps", new IconProvider);
    bool warnings = false;
    QObject::connect(&engine, &QQmlApplicationEngine::warnings, &app,
                     [&](const QList<QQmlError> &errors) {
                         warnings = true;
                         for (const auto &e : errors)
                             qWarning() << e;
                     });
    engine.load(QUrl("qrc:/ui/Main.qml"));
    if (engine.rootObjects().isEmpty())
        return 1;
    if (p.isSet("smoke-test")) {
        auto pages = std::make_shared<QStringList>(QStringList{"categories", "catalog", "installed",
                                                               "updates", "downloads", "history",
                                                               "settings", "details", "home"});
        auto *timer = new QTimer(&app);
        timer->setInterval(250);
        QObject::connect(timer, &QTimer::timeout, &app, [&engine, &app, &warnings, pages] {
            if (pages->isEmpty()) {
                app.exit(warnings ? 1 : 0);
                return;
            }
            engine.rootObjects().first()->setProperty("page", pages->takeFirst());
        });
        timer->start();
    }
    if (p.isSet("show-package") || p.isSet("preview-install")) {
        QObject::connect(&store, &StoreBackend::stateChanged, &app, [&, opened = false]() mutable {
            if (!opened && !store.loading() && store.catalogCount() > 0) {
                opened = true;
                store.openApp(
                    p.value(p.isSet("preview-install") ? "preview-install" : "show-package"));
                if (store.selected().isEmpty()) {
                    qCritical("Unknown catalog key");
                    app.exit(2);
                    return;
                }
                engine.rootObjects().first()->setProperty("page", "details");
                if (p.isSet("preview-install"))
                    store.prepare("install", p.value("preview-install"));
            }
        });
    }
    if (p.isSet("screenshot")) {
        auto save = [&] {
            QTimer::singleShot(1000, &app, [&] {
                auto *w = qobject_cast<QQuickWindow *>(engine.rootObjects().first());
                bool ok = w && w->grabWindow().save(p.value("screenshot"));
                app.exit(ok && !warnings ? 0 : 1);
            });
        };
        QObject::connect(&store, &StoreBackend::stateChanged, &app,
                         [&, save, done = false]() mutable {
                             if (!store.loading() && !done) {
                                 done = true;
                                 if (!p.isSet("show-package") && !p.isSet("preview-install"))
                                     save();
                             }
                         });
        QObject::connect(&store, &StoreBackend::selectedChanged, &app,
                         [&, save, saved = false]() mutable {
                             if (p.isSet("show-package") && !saved && !store.selected().isEmpty() &&
                                 !store.selected().value("detailsLoading").toBool()) {
                                 saved = true;
                                 save();
                             }
                         });
        QObject::connect(
            &store, &StoreBackend::pendingChanged, &app, [&, save, saved = false]() mutable {
                if (p.isSet("preview-install") && !saved && !store.pending().isEmpty()) {
                    saved = true;
                    save();
                }
            });
        QTimer::singleShot(60000, &app, [&] { app.exit(3); });
    }
    return app.exec();
}

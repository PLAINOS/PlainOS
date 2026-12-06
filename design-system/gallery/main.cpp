#include <QCommandLineParser>
#include <QGuiApplication>
#include <QLocale>
#include <QQmlApplicationEngine>
#include <QQuickStyle>
#include <QQuickWindow>
#include <QTimer>
#include <QTranslator>
int main(int argc, char **argv) {
    QGuiApplication app(argc, argv);
    app.setOrganizationName("PlainOS");
    app.setApplicationName("Design Gallery");
    QQuickStyle::setStyle("Basic");
    QCommandLineParser parser;
    parser.addHelpOption();
    parser.addOption({"smoke-test", "Load the native component gallery, without system mutations"});
    parser.addOption({"screenshot", "Save a native Qt render", "path"});
    parser.addOption({"language", "en or fr", "language", "en"});
    parser.process(app);
    QTranslator tr;
    if (parser.value("language") == "fr" && tr.load(":/i18n/design_fr.qm"))
        app.installTranslator(&tr);
    QQmlApplicationEngine engine;
    bool warnings = false;
    QObject::connect(&engine, &QQmlApplicationEngine::warnings, &app,
                     [&](const QList<QQmlError> &errors) {
                         warnings = true;
                         for (const auto &e : errors)
                             qWarning() << e;
                     });
    engine.load(QUrl("qrc:/gallery/Main.qml"));
    if (engine.rootObjects().isEmpty())
        return 1;
    if (parser.isSet("smoke-test") || parser.isSet("screenshot"))
        QTimer::singleShot(1200, &app, [&] {
            bool ok = true;
            if (parser.isSet("screenshot")) {
                auto *w = qobject_cast<QQuickWindow *>(engine.rootObjects().first());
                ok = w && w->grabWindow().save(parser.value("screenshot"));
            }
            app.exit(ok && !warnings ? 0 : 1);
        });
    return app.exec();
}

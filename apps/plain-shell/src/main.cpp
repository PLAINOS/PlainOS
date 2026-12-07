// SPDX-License-Identifier: GPL-3.0-or-later
// Plain Shell : dock, lanceur, notifications, assistant, verrou et écran de démarrage.
#include "AppCatalog.h"
#include "AppFilterModel.h"
#include "IconProvider.h"
#include "Notifications.h"
#include "NotificationService.h"
#include "ScreenLock.h"
#include "ShellSettings.h"

#include <QDateTime>
#include <QDebug>
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickWindow>
#include <QTimer>
#include <QtCore/qtenvironmentvariables.h>

using namespace plainshell;

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    QGuiApplication::setApplicationName(QStringLiteral("Plain Shell"));
    QGuiApplication::setOrganizationName(QStringLiteral("PlainOS"));
    QGuiApplication::setApplicationVersion(QStringLiteral("0.1.0"));

    ShellSettings settings(ShellSettings::defaultFilePath());
    AppCatalog catalog(AppCatalog::defaultDirectories(), ParseContext::fromEnvironment());
    AppFilterModel launcherModel(&catalog);

    NotificationCenter notifications;
    NotificationService notificationService(&notifications);
    if (!notificationService.registerOnSessionBus())
        qWarning() << "Notifications : org.freedesktop.Notifications indisponible (autre démon actif ou pas de bus de session).";

    // Aucun authentificateur réel n'est branché : le verrou ne peut pas être levé.
    ScreenLock screenLock(std::make_unique<UnavailableAuthenticator>(),
                          qEnvironmentVariable("USER", QStringLiteral("user")));

    IconProvider *icons = new IconProvider;  // propriété du moteur QML
    QQmlApplicationEngine engine;
    engine.addImageProvider(QStringLiteral("icon"), icons);
    engine.rootContext()->setContextProperty(QStringLiteral("appCatalog"), &catalog);
    engine.rootContext()->setContextProperty(QStringLiteral("launcherModel"), &launcherModel);
    engine.rootContext()->setContextProperty(QStringLiteral("notifications"), &notifications);
    engine.rootContext()->setContextProperty(QStringLiteral("screenLock"), &screenLock);
    engine.rootContext()->setContextProperty(QStringLiteral("shellSettings"), &settings);

    // Mode démonstration (captures d'écran, tests manuels) : jamais activé par défaut.
    if (qEnvironmentVariableIsSet("PLAIN_SHELL_DEMO")) {
        notifications.add(QStringLiteral("Plain Store"), 0, QStringLiteral("Mises à jour disponibles"),
                          QStringLiteral("3 paquets peuvent être mis à jour."), 0, 1);
        notifications.add(QStringLiteral("Système"), 0, QStringLiteral("Connexion rétablie"),
                          QStringLiteral("Le réseau est de nouveau disponible."), 6000, 1);
    }
    if (qEnvironmentVariableIsSet("PLAIN_SHELL_DEMO_LOCK"))
        screenLock.lock();

    engine.loadFromModule(QStringLiteral("PlainShell"), QStringLiteral("Main"));
    if (engine.rootObjects().isEmpty()) {
        qCritical() << "Plain Shell : interface QML introuvable.";
        return 1;
    }

    // Capture d'écran pour la validation : PLAIN_SHELL_SCREENSHOT=/chemin.png
    const QString screenshot = qEnvironmentVariable("PLAIN_SHELL_SCREENSHOT");
    if (!screenshot.isEmpty()) {
        const int delay = qEnvironmentVariable("PLAIN_SHELL_SCREENSHOT_DELAY_MS", QStringLiteral("2500")).toInt();
        QTimer::singleShot(delay, &app, [&engine, screenshot, &app]() {
            auto *window = qobject_cast<QQuickWindow *>(engine.rootObjects().constFirst());
            bool ok = false;
            if (window)
                ok = window->grabWindow().save(screenshot, "PNG");
            qInfo() << "capture" << screenshot << (ok ? "ok" : "échec");
            app.exit(ok ? 0 : 2);
        });
    }

    return app.exec();
}

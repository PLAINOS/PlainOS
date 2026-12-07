// SPDX-License-Identifier: GPL-3.0-or-later
#include "ShellSettings.h"

#include <QDir>
#include <QFileInfo>
#include <QStandardPaths>

namespace plainshell {
namespace {
const char *kPinnedKey = "dock/pinned";
const char *kWizardKey = "setup/completed";
const char *kAppearanceKey = "appearance/mode";
}  // namespace

ShellSettings::ShellSettings(const QString &filePath, QObject *parent)
    : QObject(parent)
    , m_settings(filePath, QSettings::IniFormat)
{
}

QString ShellSettings::defaultFilePath()
{
    return QStandardPaths::writableLocation(QStandardPaths::ConfigLocation)
        + QStringLiteral("/plainos/plain-shell.conf");
}

QStringList ShellSettings::defaultPinnedApps()
{
    return {
        QStringLiteral("org.kde.dolphin.desktop"),
        QStringLiteral("org.kde.konsole.desktop"),
        QStringLiteral("org.kde.systemsettings.desktop"),
        QStringLiteral("org.plainos.Store.desktop"),
    };
}

bool ShellSettings::wizardCompleted() const
{
    return m_settings.value(kWizardKey, false).toBool();
}

void ShellSettings::setWizardCompleted(bool completed)
{
    if (wizardCompleted() == completed)
        return;
    m_settings.setValue(kWizardKey, completed);
    m_settings.sync();
    emit wizardCompletedChanged();
}

QStringList ShellSettings::pinnedApps() const
{
    if (!m_settings.contains(kPinnedKey))
        return defaultPinnedApps();
    return m_settings.value(kPinnedKey).toStringList();
}

void ShellSettings::setPinned(const QString &appId, bool pinned)
{
    // Identifiant de fichier .desktop uniquement : pas de chemin, pas de « / ».
    if (appId.isEmpty() || appId.contains(QLatin1Char('/')) || !appId.endsWith(QStringLiteral(".desktop")))
        return;
    QStringList current = pinnedApps();
    const bool changed = pinned ? !current.contains(appId) : current.contains(appId);
    if (!changed)
        return;
    if (pinned)
        current.append(appId);
    else
        current.removeAll(appId);
    m_settings.setValue(kPinnedKey, current);
    m_settings.sync();
    emit pinnedAppsChanged();
}

QString ShellSettings::appearance() const
{
    const QString mode = m_settings.value(kAppearanceKey, QStringLiteral("dark")).toString();
    return (mode == QStringLiteral("light")) ? mode : QStringLiteral("dark");
}

void ShellSettings::setAppearance(const QString &mode)
{
    if (mode != QStringLiteral("dark") && mode != QStringLiteral("light"))
        return;
    if (appearance() == mode)
        return;
    m_settings.setValue(kAppearanceKey, mode);
    m_settings.sync();
    emit appearanceChanged();
}

}  // namespace plainshell

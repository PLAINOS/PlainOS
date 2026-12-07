// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include <QObject>
#include <QSettings>
#include <QStringList>

namespace plainshell {

// Réglages utilisateur du shell (~/.config/plainos/plain-shell.conf).
class ShellSettings : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool wizardCompleted READ wizardCompleted WRITE setWizardCompleted NOTIFY wizardCompletedChanged)
    Q_PROPERTY(QStringList pinnedApps READ pinnedApps NOTIFY pinnedAppsChanged)
    Q_PROPERTY(QString appearance READ appearance WRITE setAppearance NOTIFY appearanceChanged)

public:
    explicit ShellSettings(const QString &filePath, QObject *parent = nullptr);

    static QString defaultFilePath();
    static QStringList defaultPinnedApps();

    bool wizardCompleted() const;
    void setWizardCompleted(bool completed);

    QStringList pinnedApps() const;
    Q_INVOKABLE void setPinned(const QString &appId, bool pinned);

    QString appearance() const;
    // Valeurs acceptées : « dark » ou « light ». Toute autre valeur est ignorée.
    void setAppearance(const QString &mode);

signals:
    void wizardCompletedChanged();
    void pinnedAppsChanged();
    void appearanceChanged();

private:
    QSettings m_settings;
};

}  // namespace plainshell

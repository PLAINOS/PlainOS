#include "AppearanceController.h"
#include <QDir>
#include <QFileInfo>
#include <QSettings>
#include <QStandardPaths>
#include <cmath>
AppearanceController::AppearanceController(QObject *parent)
    : AppearanceController(QStandardPaths::writableLocation(QStandardPaths::ConfigLocation) +
                               "/plainos/appearance.ini",
                           parent) {}
AppearanceController::AppearanceController(const QString &path, QObject *parent)
    : QObject(parent), m_path(path) {
    QDir().mkpath(QFileInfo(m_path).absolutePath());
    m_debounce.setSingleShot(true);
    m_debounce.setInterval(40);
    connect(&m_watcher, &QFileSystemWatcher::fileChanged, this, [this] { m_debounce.start(); });
    connect(&m_watcher, &QFileSystemWatcher::directoryChanged, this,
            [this] { m_debounce.start(); });
    connect(&m_debounce, &QTimer::timeout, this, &AppearanceController::reload);
    reload();
}
void AppearanceController::watch() {
    auto dir = QFileInfo(m_path).absolutePath();
    if (!m_watcher.directories().contains(dir))
        m_watcher.addPath(dir);
    if (QFileInfo::exists(m_path) && !m_watcher.files().contains(m_path))
        m_watcher.addPath(m_path);
}
void AppearanceController::reload() {
    QSettings s(m_path, QSettings::IniFormat);
    s.sync();
    auto boolean = [&s](const QString &key, bool fallback) {
        auto v = s.value(key, fallback);
        auto text = v.toString().toLower();
        return text == "true" || text == "1"    ? true
               : text == "false" || text == "0" ? false
                                                : fallback;
    };
    bool dark = boolean("Theme/darkMode", true), reduced = boolean("Theme/reducedMotion", false),
         contrast = boolean("Theme/highContrast", false);
    bool ok = false;
    double scale = s.value("Theme/textScale", 1.0).toDouble(&ok);
    if (!ok || !std::isfinite(scale) || scale < 0.85 || scale > 1.6)
        scale = 1.0;
    bool differs = m_dark != dark || m_reduced != reduced || m_contrast != contrast ||
                   !qFuzzyCompare(m_scale, scale);
    m_dark = dark;
    m_reduced = reduced;
    m_contrast = contrast;
    m_scale = scale;
    if (s.status() != QSettings::NoError) {
        m_error = tr("Could not read PlainOS appearance settings.");
        Q_EMIT errorChanged();
    } else if (!m_error.isEmpty()) {
        m_error.clear();
        Q_EMIT errorChanged();
    }
    watch();
    if (differs)
        Q_EMIT changed();
}
bool AppearanceController::persist(const QString &key, const QVariant &value) {
    QSettings s(m_path, QSettings::IniFormat);
    s.setAtomicSyncRequired(true);
    s.setValue(key, value);
    s.sync();
    if (s.status() != QSettings::NoError) {
        m_error = tr("Could not save PlainOS appearance settings.");
        Q_EMIT errorChanged();
        return false;
    }
    if (!m_error.isEmpty()) {
        m_error.clear();
        Q_EMIT errorChanged();
    }
    reload();
    return true;
}
void AppearanceController::setDarkMode(bool v) {
    if (v != m_dark)
        persist("Theme/darkMode", v);
}
void AppearanceController::setReducedMotion(bool v) {
    if (v != m_reduced)
        persist("Theme/reducedMotion", v);
}
void AppearanceController::setHighContrast(bool v) {
    if (v != m_contrast)
        persist("Theme/highContrast", v);
}
void AppearanceController::setTextScale(double v) {
    if (std::isfinite(v) && v >= 0.85 && v <= 1.6 && !qFuzzyCompare(v, m_scale))
        persist("Theme/textScale", v);
}
bool AppearanceController::resetAppearance() {
    QSettings s(m_path, QSettings::IniFormat);
    s.setAtomicSyncRequired(true);
    for (const auto &key : {"darkMode", "reducedMotion", "highContrast", "textScale"})
        s.remove("Theme/" + QString::fromLatin1(key));
    s.sync();
    if (s.status() != QSettings::NoError) {
        m_error = tr("Could not reset PlainOS appearance settings.");
        Q_EMIT errorChanged();
        return false;
    }
    reload();
    return true;
}

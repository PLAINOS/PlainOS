#pragma once
#include <QFileSystemWatcher>
#include <QObject>
#include <QTimer>
#include <QtQml/qqmlregistration.h>
class AppearanceController : public QObject {
    Q_OBJECT
    QML_NAMED_ELEMENT(Appearance)
    QML_SINGLETON
    Q_PROPERTY(bool darkMode READ darkMode WRITE setDarkMode NOTIFY changed)
    Q_PROPERTY(bool reducedMotion READ reducedMotion WRITE setReducedMotion NOTIFY changed)
    Q_PROPERTY(bool highContrast READ highContrast WRITE setHighContrast NOTIFY changed)
    Q_PROPERTY(double textScale READ textScale WRITE setTextScale NOTIFY changed)
    Q_PROPERTY(QString lastError READ lastError NOTIFY errorChanged)
  public:
    explicit AppearanceController(QObject *parent = nullptr);
    explicit AppearanceController(const QString &path, QObject *parent = nullptr);
    bool darkMode() const { return m_dark; }
    bool reducedMotion() const { return m_reduced; }
    bool highContrast() const { return m_contrast; }
    double textScale() const { return m_scale; }
    QString lastError() const { return m_error; }
    void setDarkMode(bool v);
    void setReducedMotion(bool v);
    void setHighContrast(bool v);
    void setTextScale(double v);
    Q_INVOKABLE bool resetAppearance();
  Q_SIGNALS:
    void changed();
    void errorChanged();

  private:
    bool persist(const QString &key, const QVariant &value);
    void reload();
    void watch();
    QString m_path, m_error;
    bool m_dark = true, m_reduced = false, m_contrast = false;
    double m_scale = 1.0;
    QFileSystemWatcher m_watcher;
    QTimer m_debounce;
};

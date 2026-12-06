#pragma once
#include <QIcon>
#include <QQuickImageProvider>
#include <QUrl>
class IconProvider : public QQuickImageProvider {
  public:
    IconProvider() : QQuickImageProvider(QQuickImageProvider::Pixmap) {}
    QPixmap requestPixmap(const QString &id, QSize *size, const QSize &requested) override {
        QSize s = requested.isValid() ? requested : QSize(64, 64);
        s = s.boundedTo(QSize(256, 256));
        auto name = QUrl::fromPercentEncoding(id.toUtf8());
        QIcon icon;
        if (!name.contains('/') && !name.contains('\\'))
            icon = QIcon::fromTheme(name);
        QPixmap p;
        if (!icon.isNull())
            p = icon.pixmap(s);
        else
            p = QIcon(":/qt/qml/PlainOS/Design/icons/generic-app.svg").pixmap(s);
        if (size)
            *size = p.size();
        return p;
    }
};

// SPDX-License-Identifier: GPL-3.0-or-later
#include "IconProvider.h"

#include <QFileInfo>
#include <QIcon>
#include <QLinearGradient>
#include <QPainter>
#include <QPainterPath>

namespace plainshell {

IconProvider::IconProvider()
    : QQuickImageProvider(QQuickImageProvider::Pixmap)
{
}

QPixmap IconProvider::requestPixmap(const QString &id, QSize *size, const QSize &requestedSize)
{
    const int edge = requestedSize.isValid() && requestedSize.width() > 0 ? requestedSize.width() : 64;
    if (size)
        *size = QSize(edge, edge);

    if (id.startsWith(QLatin1Char('/'))) {
        const QFileInfo info(id);
        if (info.isFile() && info.size() < 4 * 1024 * 1024) {
            const QPixmap pixmap(id);
            if (!pixmap.isNull())
                return pixmap.scaled(edge, edge, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        }
    } else if (!id.isEmpty() && QIcon::hasThemeIcon(id)) {
        const QPixmap pixmap = QIcon::fromTheme(id).pixmap(edge, edge);
        if (!pixmap.isNull())
            return pixmap;
    }
    return placeholder(id.isEmpty() ? QStringLiteral("?") : id.section(QLatin1Char('.'), -1), edge);
}

QPixmap IconProvider::placeholder(const QString &label, int edge)
{
    QPixmap pixmap(edge, edge);
    pixmap.fill(Qt::transparent);
    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing, true);

    QPainterPath path;
    path.addRoundedRect(QRectF(0, 0, edge, edge), edge * 0.24, edge * 0.24);
    QLinearGradient gradient(0, 0, edge, edge);
    gradient.setColorAt(0.0, QColor(0x75, 0x47, 0xFF));  // primaryStart des tokens
    gradient.setColorAt(1.0, QColor(0x3D, 0x43, 0xC9));  // primaryEnd
    painter.fillPath(path, gradient);

    QString initial = label.trimmed().left(1).toUpper();
    if (initial.isEmpty())
        initial = QStringLiteral("?");
    QFont font = painter.font();
    font.setPixelSize(static_cast<int>(edge * 0.45));
    font.setBold(true);
    painter.setFont(font);
    painter.setPen(QColor(0xFF, 0xFF, 0xFF));
    painter.drawText(QRectF(0, 0, edge, edge), Qt::AlignCenter, initial);
    painter.end();
    return pixmap;
}

}  // namespace plainshell

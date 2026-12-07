// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include <QQuickImageProvider>

namespace plainshell {

// Fournit les icônes via image://icon/<nom|chemin>. Repli : une tuile
// arrondie portant l'initiale, sans réseau ni téléchargement.
class IconProvider : public QQuickImageProvider
{
public:
    IconProvider();

    QPixmap requestPixmap(const QString &id, QSize *size, const QSize &requestedSize) override;

    static QPixmap placeholder(const QString &label, int edge);
};

}  // namespace plainshell

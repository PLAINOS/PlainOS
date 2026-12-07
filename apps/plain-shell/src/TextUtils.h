// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include <QString>
#include <QStringList>

namespace plainshell::text {

// Minuscules, sans accents (NFKD puis suppression des marques combinantes).
// Sert à la recherche : « éditeur » correspond à « Editeur ».
QString fold(const QString &value);

// Supprime toute balise et décode quelques entités HTML. Le texte d'une
// notification est une donnée non fiable : il est affiché comme texte brut.
QString stripMarkup(const QString &value, int maxLength = 500);

// Locales utilisables pour choisir Name[xx] : fr_FR, fr, en_US, en…
QStringList localeCandidates();

}  // namespace plainshell::text

// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include <QByteArray>
#include <QString>
#include <QStringList>

#include <functional>
#include <optional>

namespace plainshell {

// Lanceur d'application lu depuis un fichier .desktop (spécification freedesktop).
struct DesktopEntry {
    QString id;               // nom de fichier, ex. org.kde.dolphin.desktop
    QString name;             // nom localisé
    QString comment;
    QString icon;
    QStringList categories;
    QStringList argv;         // Exec découpé, codes de champ retirés ; argv[0] = programme
};

// Contexte de lecture : locales, bureau courant, et vérification de TryExec.
struct ParseContext {
    QStringList locales;
    QStringList currentDesktops;
    std::function<bool(const QString &program)> programExists;

    static ParseContext fromEnvironment();
};

// Décode les séquences d'échappement du type « string » (\s \n \t \r \\).
QString unescapeString(const QString &raw);

// Découpe une valeur Exec selon les règles de guillemets de la spécification.
// Retourne std::nullopt pour une syntaxe invalide (guillemet non fermé, code
// de champ inconnu, programme vide ou contenant « = »).
std::optional<QStringList> splitExec(const QString &exec);

// Analyse un fichier .desktop. Retourne std::nullopt si l'entrée ne doit pas
// être affichée ou lancée : type différent d'Application, Hidden, NoDisplay,
// OnlyShowIn/NotShowIn, TryExec absent, Exec invalide, Name absent, UTF-8 invalide.
std::optional<DesktopEntry> parseDesktopEntry(const QByteArray &content,
                                              const QString &id,
                                              const ParseContext &context);

}  // namespace plainshell

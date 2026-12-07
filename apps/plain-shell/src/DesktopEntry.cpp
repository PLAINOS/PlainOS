// SPDX-License-Identifier: GPL-3.0-or-later
#include "DesktopEntry.h"
#include "TextUtils.h"

#include <QFileInfo>
#include <QtCore/qtenvironmentvariables.h>
#include <QMap>
#include <QStandardPaths>
#include <QStringDecoder>

namespace plainshell {
namespace {

// Codes de champ de la spécification : retirés (aucun fichier n'est passé ici).
bool isRemovedFieldCode(QChar c)
{
    static const QString codes = QStringLiteral("fFuUdDnNickvm");
    return codes.contains(c);
}

QString trimmed(const QString &s)
{
    return s.trimmed();
}

bool isTrue(const QString &value)
{
    return value.compare(QStringLiteral("true"), Qt::CaseInsensitive) == 0;
}

// Choisit la meilleure clé localisée : Name[fr_FR], puis Name[fr], puis Name.
QString localized(const QMap<QString, QString> &keys, const QString &base, const QStringList &locales)
{
    for (const QString &locale : locales) {
        const QString key = base + QLatin1Char('[') + locale + QLatin1Char(']');
        if (keys.contains(key) && !keys.value(key).isEmpty())
            return keys.value(key);
    }
    return keys.value(base);
}

}  // namespace

ParseContext ParseContext::fromEnvironment()
{
    ParseContext ctx;
    ctx.locales = text::localeCandidates();
    const QString desktops = qEnvironmentVariable("XDG_CURRENT_DESKTOP");
    ctx.currentDesktops = desktops.split(QLatin1Char(':'), Qt::SkipEmptyParts);
    ctx.programExists = [](const QString &program) {
        if (program.startsWith(QLatin1Char('/')))
            return QFileInfo(program).isExecutable();
        return !QStandardPaths::findExecutable(program).isEmpty();
    };
    return ctx;
}

QString unescapeString(const QString &raw)
{
    QString out;
    out.reserve(raw.size());
    for (qsizetype i = 0; i < raw.size(); ++i) {
        const QChar c = raw.at(i);
        if (c != QLatin1Char('\\') || i + 1 >= raw.size()) {
            out.append(c);
            continue;
        }
        const QChar next = raw.at(++i);
        switch (next.unicode()) {
        case 's': out.append(QLatin1Char(' ')); break;
        case 'n': out.append(QLatin1Char('\n')); break;
        case 't': out.append(QLatin1Char('\t')); break;
        case 'r': out.append(QLatin1Char('\r')); break;
        case '\\': out.append(QLatin1Char('\\')); break;
        default:
            // Séquence inconnue : conservée telle quelle.
            out.append(QLatin1Char('\\'));
            out.append(next);
        }
    }
    return out;
}

std::optional<QStringList> splitExec(const QString &exec)
{
    QStringList argv;
    QString current;
    bool inToken = false;
    bool inQuotes = false;

    auto flush = [&]() {
        if (inToken) {
            argv.append(current);
            current.clear();
            inToken = false;
        }
    };

    for (qsizetype i = 0; i < exec.size(); ++i) {
        const QChar c = exec.at(i);
        if (inQuotes) {
            if (c == QLatin1Char('"')) {
                inQuotes = false;
            } else if (c == QLatin1Char('%')) {
                if (i + 1 >= exec.size())
                    return std::nullopt;
                const QChar code = exec.at(++i);
                if (code == QLatin1Char('%'))
                    current.append(QLatin1Char('%'));
                else if (!isRemovedFieldCode(code))
                    return std::nullopt;
            } else if (c == QLatin1Char('\\') && i + 1 < exec.size()) {
                const QChar next = exec.at(++i);
                if (next == QLatin1Char('"') || next == QLatin1Char('`')
                    || next == QLatin1Char('$') || next == QLatin1Char('\\')) {
                    current.append(next);
                } else {
                    return std::nullopt;
                }
            } else {
                current.append(c);
            }
            continue;
        }
        if (c == QLatin1Char(' ') || c == QLatin1Char('\t')) {
            flush();
        } else if (c == QLatin1Char('"')) {
            inQuotes = true;
            inToken = true;
        } else if (c == QLatin1Char('%')) {
            if (i + 1 >= exec.size())
                return std::nullopt;
            const QChar code = exec.at(++i);
            if (code == QLatin1Char('%')) {
                current.append(QLatin1Char('%'));
                inToken = true;
            } else if (!isRemovedFieldCode(code)) {
                return std::nullopt;
            }
            // Un code retiré seul ne crée pas d'argument vide.
        } else {
            current.append(c);
            inToken = true;
        }
    }
    if (inQuotes)
        return std::nullopt;
    flush();

    if (argv.isEmpty() || argv.first().isEmpty() || argv.first().contains(QLatin1Char('=')))
        return std::nullopt;
    return argv;
}

std::optional<DesktopEntry> parseDesktopEntry(const QByteArray &content,
                                              const QString &id,
                                              const ParseContext &context)
{
    QStringDecoder decoder(QStringDecoder::Utf8);
    const QString source = decoder(content);
    if (decoder.hasError())
        return std::nullopt;

    QMap<QString, QString> keys;
    bool inMainGroup = false;
    bool sawMainGroup = false;
    for (QString line : source.split(QLatin1Char('\n'))) {
        line = trimmed(line);
        if (line.isEmpty() || line.startsWith(QLatin1Char('#')))
            continue;
        if (line.startsWith(QLatin1Char('['))) {
            // Seul le groupe principal compte ; les actions sont ignorées.
            inMainGroup = (line == QStringLiteral("[Desktop Entry]"));
            if (inMainGroup)
                sawMainGroup = true;
            else if (sawMainGroup)
                break;
            continue;
        }
        if (!inMainGroup)
            continue;
        const qsizetype eq = line.indexOf(QLatin1Char('='));
        if (eq <= 0)
            continue;
        const QString key = trimmed(line.left(eq));
        if (!keys.contains(key))  // la première occurrence gagne
            keys.insert(key, trimmed(line.mid(eq + 1)));
    }
    if (!sawMainGroup)
        return std::nullopt;

    if (keys.value(QStringLiteral("Type"), QStringLiteral("Application")) != QStringLiteral("Application"))
        return std::nullopt;
    if (isTrue(keys.value(QStringLiteral("Hidden"))) || isTrue(keys.value(QStringLiteral("NoDisplay"))))
        return std::nullopt;

    const QStringList onlyIn = keys.value(QStringLiteral("OnlyShowIn")).split(QLatin1Char(';'), Qt::SkipEmptyParts);
    const QStringList notIn = keys.value(QStringLiteral("NotShowIn")).split(QLatin1Char(';'), Qt::SkipEmptyParts);
    const QStringList &desktops = context.currentDesktops;
    if (!onlyIn.isEmpty()) {
        bool match = false;
        for (const QString &d : desktops)
            match = match || onlyIn.contains(d);
        if (!match)
            return std::nullopt;
    }
    for (const QString &d : desktops) {
        if (notIn.contains(d))
            return std::nullopt;
    }

    const QString tryExec = unescapeString(keys.value(QStringLiteral("TryExec")));
    if (!tryExec.isEmpty() && context.programExists && !context.programExists(tryExec))
        return std::nullopt;

    const QString name = localized(keys, QStringLiteral("Name"), context.locales);
    if (name.isEmpty())
        return std::nullopt;

    const auto argv = splitExec(unescapeString(keys.value(QStringLiteral("Exec"))));
    if (!argv)
        return std::nullopt;

    DesktopEntry entry;
    entry.id = id;
    entry.name = name;
    entry.comment = localized(keys, QStringLiteral("Comment"), context.locales);
    entry.icon = unescapeString(keys.value(QStringLiteral("Icon")));
    entry.categories = unescapeString(keys.value(QStringLiteral("Categories")))
                           .split(QLatin1Char(';'), Qt::SkipEmptyParts);
    entry.argv = *argv;
    return entry;
}

}  // namespace plainshell

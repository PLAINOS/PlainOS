// SPDX-License-Identifier: GPL-3.0-or-later
#include "TextUtils.h"

#include <QLocale>
#include <QRegularExpression>

namespace plainshell::text {

QString fold(const QString &value)
{
    const QString decomposed = value.normalized(QString::NormalizationForm_KD);
    QString out;
    out.reserve(decomposed.size());
    for (const QChar c : decomposed) {
        const QChar::Category cat = c.category();
        if (cat == QChar::Mark_NonSpacing || cat == QChar::Mark_SpacingCombining
            || cat == QChar::Mark_Enclosing)
            continue;
        out.append(c.toLower());
    }
    return out;
}

QString stripMarkup(const QString &value, int maxLength)
{
    static const QRegularExpression tags(QStringLiteral("<[^>]*>"));
    QString out = value;
    out.remove(tags);
    out.replace(QStringLiteral("&lt;"), QStringLiteral("<"));
    out.replace(QStringLiteral("&gt;"), QStringLiteral(">"));
    out.replace(QStringLiteral("&quot;"), QStringLiteral("\""));
    out.replace(QStringLiteral("&apos;"), QStringLiteral("'"));
    out.replace(QStringLiteral("&amp;"), QStringLiteral("&"));
    out = out.simplified();
    if (out.size() > maxLength)
        out = out.left(maxLength - 1) + QStringLiteral("…");
    return out;
}

QStringList localeCandidates()
{
    QStringList out;
    const QStringList languages = QLocale::system().uiLanguages();
    for (QString tag : languages) {
        tag.replace(QLatin1Char('-'), QLatin1Char('_'));
        if (!out.contains(tag))
            out.append(tag);
        const QString lang = tag.section(QLatin1Char('_'), 0, 0);
        if (!lang.isEmpty() && !out.contains(lang))
            out.append(lang);
    }
    return out;
}

}  // namespace plainshell::text

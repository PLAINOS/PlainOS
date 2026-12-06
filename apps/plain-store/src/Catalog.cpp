#include "Catalog.h"
#include "Safety.h"
#include <AppStreamQt/developer.h>
#include <AppStreamQt/icon.h>
#include <AppStreamQt/image.h>
#include <AppStreamQt/pool.h>
#include <AppStreamQt/screenshot.h>
#include <QDir>
#include <QFile>
#include <QLocale>
#include <QProcess>
#include <QProcessEnvironment>
#include <QRegularExpression>
#include <QSet>
ProcessResult readCommand(const QString &program, const QStringList &args, int timeout) {
    QProcess p;
    auto env = QProcessEnvironment::systemEnvironment();
    env.insert("LC_ALL", "C.UTF-8");
    p.setProcessEnvironment(env);
    p.start(program, args);
    ProcessResult r;
    if (!p.waitForStarted(5000)) {
        r.error = p.errorString();
        return r;
    }
    if (!p.waitForFinished(timeout)) {
        p.kill();
        p.waitForFinished();
        r.error = "Command timed out: " + program;
        return r;
    }
    r.code = p.exitCode();
    r.out = QString::fromUtf8(p.readAllStandardOutput());
    r.error = QString::fromUtf8(p.readAllStandardError());
    r.ok = p.exitStatus() == QProcess::NormalExit && r.code == 0;
    if (!r.ok && r.error.trimmed().isEmpty())
        r.error = program + " exited unsuccessfully (" + QString::number(r.code) + ")";
    return r;
}
QVariantMap Catalog::parseDeb822(const QString &text) {
    QVariantMap m;
    QString key;
    for (const auto &line : text.split('\n')) {
        if (line.isEmpty()) {
            if (!m.isEmpty())
                break;
            continue;
        }
        if (line.startsWith(' ') && !key.isEmpty())
            m[key] = m[key].toString() + "\n" + line.mid(1);
        else {
            int colon = line.indexOf(':');
            if (colon > 0) {
                key = line.left(colon);
                m[key] = line.mid(colon + 1).trimmed();
            }
        }
    }
    return m;
}
QMap<QString, QString> Catalog::installedPackages(const QString &text) {
    QMap<QString, QString> result;
    for (const auto &line : text.split('\n')) {
        auto cols = line.split('\t');
        if (cols.size() >= 3 && cols[1] == "ii ")
            result.insert(cols[0], cols[2]);
    }
    return result;
}
QVariantMap Catalog::aptDetails(const QString &package) {
    if (!Safety::packageName(package))
        return {{"error", "Invalid Debian package name"}};
    auto out = readCommand("/usr/bin/apt-cache", {"show", "--no-all-versions", package});
    if (!out.ok)
        return {{"error", out.error}};
    auto m = parseDeb822(out.out);
    auto policy = readCommand("/usr/bin/apt-cache", {"policy", package});
    QString size;
    if (m.contains("Size"))
        size = QString::number(m["Size"].toULongLong() / 1024.0 / 1024.0, 'f', 1) + " MiB";
    return {{"version", m["Version"]},
            {"downloadSize", size},
            {"installedSize",
             m.contains("Installed-Size")
                 ? QString::number(m["Installed-Size"].toULongLong() / 1024.0, 'f', 1) + " MiB"
                 : QString()},
            {"description", m["Description"]},
            {"maintainer", m["Maintainer"]},
            {"dependencies", m["Depends"]},
            {"recommends", m["Recommends"]},
            {"policy", policy.out},
            {"essential", m["Essential"].toString() == "yes"},
            {"homepage", m["Homepage"]}};
}
CatalogResult Catalog::load() {
    CatalogResult out;
    auto dpkg = readCommand("/usr/bin/dpkg-query",
                            {"-W", "-f=${binary:Package}\t${db:Status-Abbrev}\t${Version}\n"});
    if (!dpkg.ok)
        out.warnings << dpkg.error;
    auto installed = installedPackages(dpkg.out);
    AppStream::Pool pool;
    pool.setLocale(QLocale().name());
    pool.setFlags(AppStream::Pool::Flags(AppStream::Pool::FlagLoadOsCatalog) |
                  AppStream::Pool::FlagLoadOsMetainfo | AppStream::Pool::FlagLoadOsDesktopFiles |
                  AppStream::Pool::FlagLoadFlatpak);
    if (!pool.load())
        out.warnings << pool.lastError();
    QMap<QString, QVariantMap> metadata;
    QSet<QString> keys;
    const QMap<QString, QString> equivalents = {{"firefox-esr", "org.mozilla.firefox"},
                                                {"vlc", "org.videolan.VLC"},
                                                {"gimp", "org.gimp.GIMP"},
                                                {"blender", "org.blender.Blender"},
                                                {"inkscape", "org.inkscape.Inkscape"},
                                                {"krita", "org.kde.krita"},
                                                {"kdenlive", "org.kde.kdenlive"},
                                                {"kate", "org.kde.kate"}};
    for (const auto &c : pool.componentsByKind(AppStream::Component::KindDesktopApp)) {
        QVariantList shots;
        for (const auto &shot : c.screenshotsAll())
            for (const auto &img : shot.images())
                if (img.kind() == AppStream::Image::KindSource &&
                    Safety::safeMedia(img.url().toString())) {
                    shots << QVariantMap{{"url", img.url().toString()},
                                         {"caption", shot.caption()}};
                    break;
                }
        QString icon;
        for (const auto &i : c.icons())
            if (i.kind() == AppStream::Icon::KindStock) {
                icon = i.name();
                break;
            }
        QString releaseDate;
        auto releases = c.releasesPlain();
        releases.sort();
        auto rel = releases.entries();
        if (!rel.isEmpty() && rel.first().timestamp().isValid())
            releaseDate = rel.first().timestamp().toString(Qt::ISODate);
        QVariantMap a = {{"id", c.id()},
                         {"name", c.name()},
                         {"summary", c.summary()},
                         {"description", Safety::plainText(c.description())},
                         {"publisher", c.developer().name()},
                         {"categories", c.categories()},
                         {"screenshots", shots},
                         {"icon", icon},
                         {"releaseDate", releaseDate},
                         {"license", c.projectLicense()},
                         {"verifiedPublisher", false}};
        metadata[c.id()] = a;
        for (const auto &pkg : c.packageNames()) {
            if (!Safety::packageName(pkg))
                continue;
            auto b = a;
            auto key = "apt:" + pkg;
            if (keys.contains(key))
                continue;
            keys.insert(key);
            QString iv = installed.value(pkg, installed.value(pkg + ":amd64"));
            b.insert("equivalence", equivalents.value(pkg, c.id().toLower().remove(".desktop")));
            b.insert("key", key);
            b.insert("package", pkg);
            b.insert("format", "APT / DEB");
            b.insert("scope", "system");
            b.insert("remote", "configured-apt");
            b.insert("installed", !iv.isEmpty());
            b.insert("installedVersion", iv);
            b.insert("version", iv);
            out.apps << b;
        }
    }
    // Real package-manager entries ensure discovery still works if AppStream is absent.
    QStringList featured = {"firefox-esr", "vlc",      "gimp",     "libreoffice", "inkscape",
                            "blender",     "kate",     "kdenlive", "keepassxc",   "thunderbird",
                            "chromium",    "audacity", "krita",    "hello"};
    auto records =
        readCommand("/usr/bin/apt-cache", QStringList{"show", "--no-all-versions"} + featured);
    for (const auto &record : records.out.split("\n\n")) {
        auto m = parseDeb822(record);
        QString pkg = m["Package"].toString();
        if (!Safety::packageName(pkg))
            continue;
        auto key = "apt:" + pkg;
        if (keys.contains(key))
            continue;
        keys.insert(key);
        QString desc = m["Description"].toString(),
                iv = installed.value(pkg, installed.value(pkg + ":amd64"));
        out.apps << QVariantMap{{"key", key},
                                {"id", pkg},
                                {"package", pkg},
                                {"name", pkg},
                                {"summary", desc.section('\n', 0, 0)},
                                {"description", desc},
                                {"format", "APT / DEB"},
                                {"scope", "system"},
                                {"remote", "configured-apt"},
                                {"installed", !iv.isEmpty()},
                                {"installedVersion", iv},
                                {"version", m["Version"]},
                                {"publisher", QString()},
                                {"categories", QStringList{}},
                                {"screenshots", QVariantList{}},
                                {"icon", QString()},
                                {"verifiedPublisher", false}};
    }
    for (const auto &scope : QStringList{"user", "system"}) {
        auto list =
            readCommand("/usr/bin/flatpak", {"list", "--" + scope, "--app",
                                             "--columns=application,ref,origin,name,version,size"});
        if (!list.ok) {
            out.warnings << list.error;
            continue;
        }
        QMap<QString, QStringList> fi;
        for (const auto &line : list.out.split('\n')) {
            auto col = line.split('\t');
            if (col.size() >= 5)
                fi[col[1]] = col;
        }
        auto remotes = readCommand("/usr/bin/flatpak",
                                   {"remotes", "--" + scope, "--columns=name,url,options"});
        out.repositories += "Flatpak (" + scope + ")\n" + remotes.out + "\n";
        auto available =
            readCommand("/usr/bin/flatpak", {"remote-ls", "--" + scope, "--cached", "--app",
                                             "--columns=application,ref,origin,name,version,"
                                             "description,installed-size,download-size"});
        QSet<QString> seen;
        auto append = [&](const QStringList &col, bool installedFallback = false) {
            if (col.size() < 5 || !Safety::flatpakRef(col[1]))
                return;
            QString key = "flatpak:" + scope + ":" + col[2] + ":" + col[1];
            if (keys.contains(key))
                return;
            keys.insert(key);
            seen.insert(col[1]);
            auto b = metadata.value(col[0]);
            b["id"] = col[0];
            b["key"] = key;
            b["package"] = col[1];
            b["name"] = col[3];
            b["equivalence"] = col[0];
            if (col.size() > 5 && !installedFallback)
                b["summary"] = col[5];
            if (col.size() > 7) {
                b["installedSize"] = col[6];
                b["downloadSize"] = col[7];
            }
            if (fi.contains(col[1]) && fi[col[1]].size() > 5)
                b["installedSize"] = fi[col[1]][5];
            b["format"] = "Flatpak";
            b["scope"] = scope;
            b["remote"] = col[2];
            b["version"] = col[4];
            b["installed"] = fi.contains(col[1]);
            b["installedVersion"] = fi.contains(col[1]) ? fi[col[1]][4] : QString();
            b["verifiedPublisher"] = false;
            out.apps << b;
        };
        for (const auto &line : available.out.split('\n'))
            append(line.split('\t'));
        for (const auto &cols : fi)
            if (!seen.contains(cols[1]))
                append(cols, true);
    }
    auto policy = readCommand("/usr/bin/apt-cache", {"policy"});
    out.repositories = "APT / dpkg\n" + policy.out + "\n" + out.repositories;
    if (out.apps.isEmpty())
        out.warnings << "No AppStream catalog found. Refresh the Debian metadata first.";
    return out;
}

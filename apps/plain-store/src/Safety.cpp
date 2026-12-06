#include "Safety.h"
#include <QCryptographicHash>
#include <QJsonArray>
#include <QJsonDocument>
#include <QRegularExpression>
#include <QUrl>
#include <QXmlStreamReader>
#include <algorithm>
namespace Safety {
bool packageName(const QString &s) {
    static const QRegularExpression re("^[a-z0-9][a-z0-9+.-]+(?::[a-z0-9][a-z0-9-]*)?$");
    return s.size() < 200 && re.match(s).hasMatch();
}
bool flatpakRef(const QString &s) {
    static const QRegularExpression re(
        "^(app|runtime)/[A-Za-z0-9_-]+(?:\\.[A-Za-z0-9_-]+)+/[A-Za-z0-9_-]+/[A-Za-z0-9_.-]+$");
    return s.size() < 300 && re.match(s).hasMatch();
}
bool protectedPackage(const QString &s) {
    const auto n = s.section(':', 0, 0);
    static const QStringList blocked = {"apt",
                                        "dpkg",
                                        "systemd",
                                        "systemd-sysv",
                                        "libc6",
                                        "sudo",
                                        "polkitd",
                                        "packagekit",
                                        "bash",
                                        "coreutils",
                                        "base-files",
                                        "debian-archive-keyring",
                                        "plain-store",
                                        "plasma-desktop",
                                        "plasma-workspace",
                                        "kwin-wayland",
                                        "network-manager",
                                        "login",
                                        "passwd",
                                        "mount",
                                        "util-linux",
                                        "linux-image-amd64"};
    return blocked.contains(n) || n.startsWith("linux-image-");
}
bool safeMedia(const QString &s) {
    QUrl u(s);
    return u.isValid() && u.scheme() == "https" && u.userInfo().isEmpty() &&
           (u.port() == -1 || u.port() == 443) &&
           QStringList{"screenshots.debian.net", "appstream.debian.org", "dl.flathub.org",
                       "flathub.org"}
               .contains(u.host());
}
QString fingerprint(const QVariantList &operations) {
    QStringList rows;
    for (const auto &v : operations) {
        auto m = v.toMap();
        rows << m.value("action").toString() + "|" + m.value("id").toString() + "|" +
                    m.value("remote").toString() + "|" + m.value("commit").toString();
    }
    std::sort(rows.begin(), rows.end());
    return QString::fromLatin1(
        QCryptographicHash::hash(rows.join('\n').toUtf8(), QCryptographicHash::Sha256).toHex());
}
QString plainText(const QString &html) {
    QXmlStreamReader xml("<root>" + html + "</root>");
    QString out;
    while (!xml.atEnd()) {
        xml.readNext();
        if (xml.isCharacters())
            out += xml.text();
        else if (xml.isEndElement() && (xml.name() == u"p" || xml.name() == u"li"))
            out += "\n";
    }
    if (xml.hasError()) {
        out = html;
        out.remove(QRegularExpression("<[^>]*>"));
    }
    return out.trimmed();
}
} // namespace Safety

#include "listfile.h"

#include "media.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QStringDecoder>
#include <QUrl>

namespace reelo {

namespace {
const int kMaxEntries = 5000;
const qint64 kMaxBytes = 4 * 1024 * 1024;

// Lists are UTF-8 today; old .m3u and .pls files are in the writer's own 8-bit code page.
QString decode(const QByteArray &bytes)
{
    QStringDecoder utf8(QStringDecoder::Utf8, QStringDecoder::Flag::Stateless);
    const QString text = utf8.decode(bytes);
    return utf8.hasError() ? QString::fromLatin1(bytes) : text;
}
} // namespace

bool isListFile(const QString &path)
{
    const QString ext = QFileInfo(path).suffix().toLower();
    return ext == QLatin1String("m3u") || ext == QLatin1String("m3u8") || ext == QLatin1String("pls");
}

QStringList parseList(const QByteArray &text, bool pls)
{
    QStringList out;
    QByteArray body = text;
    if (body.startsWith("\xEF\xBB\xBF"))
        body.remove(0, 3);
    if (!pls && body.contains("#EXT-X-"))
        return out;
    for (const QByteArray &raw : body.split('\n')) {
        if (out.size() >= kMaxEntries)
            break;
        const QString line = decode(raw).trimmed();
        if (line.isEmpty())
            continue;
        if (pls) {
            // File1=/music/a.mp3 (Title1=, Length1= and the [playlist] header are not entries).
            const qsizetype eq = line.indexOf(u'=');
            if (eq > 4 && line.left(4).compare(QLatin1String("File"), Qt::CaseInsensitive) == 0) {
                bool number = false;
                line.mid(4, eq - 4).toInt(&number);
                const QString value = line.mid(eq + 1).trimmed();
                if (number && !value.isEmpty())
                    out.append(value);
            }
        } else if (!line.startsWith(u'#')) {
            out.append(line);
        }
    }
    return out;
}

QStringList readListFile(const QString &path, bool *ok)
{
    if (ok)
        *ok = false;
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly))
        return {};
    const QByteArray text = f.read(kMaxBytes);
    const bool pls = QFileInfo(path).suffix().compare(QLatin1String("pls"), Qt::CaseInsensitive) == 0;
    if (!pls && text.contains("#EXT-X-"))
        return {};
    if (ok)
        *ok = true;
    const QDir folder = QFileInfo(path).absoluteDir();
    QStringList out;
    for (QString entry : parseList(text, pls)) {
        if (entry.contains(QLatin1String("://"))) {
            out.append(entry);
            continue;
        }
        // Lists written on Windows use backslashes; a drive letter can't be found here anyway.
        if (entry.contains(u'\\') && !entry.contains(u'/'))
            entry.replace(u'\\', u'/');
        entry = expandHome(entry);
        out.append(QDir::cleanPath(QDir::isAbsolutePath(entry) ? entry : folder.absoluteFilePath(entry)));
    }
    return out;
}

} // namespace reelo

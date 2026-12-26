// Core tests: settings, queue, library, theme tokens, default app. No window, no mpv.
#include "config.h"
#include "defaultapp.h"
#include "library.h"
#include "listfile.h"
#include "media.h"
#include "playlist.h"
#include "theme.h"

#include <QFile>
#include <QJsonArray>
#include <QJsonObject>
#include <QTemporaryDir>
#include <QSignalSpy>
#include <QTest>

using namespace reelo;

static void touch(const QString &path, const QByteArray &data = "x")
{
    QFile f(path);
    QVERIFY(f.open(QIODevice::WriteOnly));
    f.write(data);
}

class TstCore : public QObject {
    Q_OBJECT
private slots:
    void kinds()
    {
        QCOMPARE(kindOf("/a/b.MKV"), Kind::Video);
        QCOMPARE(kindOf("song.flac"), Kind::Audio);
        QCOMPARE(kindOf("subs.srt"), Kind::None);
        QCOMPARE(kindOf("noext"), Kind::None);
    }

    void naturalOrder()
    {
        QStringList n{"ep10.mkv", "Ep2.mkv", "ep1.mkv"};
        naturalSort(n);
        QCOMPARE(n, QStringList({"ep1.mkv", "Ep2.mkv", "ep10.mkv"}));
    }

    void configDefaultsAndValidation()
    {
        QTemporaryDir dir;
        const QString path = dir.filePath("c/config.json");
        Config c(path);
        QCOMPARE(c.boolean("resume"), true);
        QCOMPARE(c.text("hwdec"), QString("auto"));
        QCOMPARE(c.text("library"), QString("~/Downloads"));
        QVERIFY(c.set("resume", "off").isEmpty());
        QVERIFY(c.set("hwdec", "off").isEmpty());
        QVERIFY(!c.set("hwdec", "vaapi").isEmpty());
        QVERIFY(!c.set("sub_lang", "en;rm -rf").isEmpty());
        QVERIFY(c.set("sub_lang", "en,eng").isEmpty());
        QVERIFY(!c.set("nope", "1").isEmpty());
        QVERIFY(!c.set("library", "relative/dir").isEmpty());
        Config again(path);
        QCOMPARE(again.boolean("resume"), false);
        QCOMPARE(again.text("hwdec"), QString("off"));
        QCOMPARE(again.text("sub_lang"), QString("en,eng"));
        QVERIFY(again.reset("resume").isEmpty());
        Config third(path);
        QCOMPARE(third.boolean("resume"), true);
        const QJsonArray list = third.describe().value("settings").toArray();
        QCOMPARE(list.size(), keys().size());
    }

    void configIgnoresBadFile()
    {
        QTemporaryDir dir;
        const QString path = dir.filePath("config.json");
        touch(path, "{\"resume\": \"maybe\", \"hwdec\": \"off\", \"junk\": 1, \"keep_awake\": false}");
        Config c(path);
        QCOMPARE(c.boolean("resume"), true);
        QCOMPARE(c.text("hwdec"), QString("off"));
        QCOMPARE(c.boolean("keep_awake"), false);
        touch(path, "not json");
        c.load();
        QCOMPARE(c.text("hwdec"), QString("auto"));
    }

    void playlistFolderAndNavigation()
    {
        QTemporaryDir dir;
        for (const char *n : {"b 10.mkv", "b 2.mkv", "b 1.mp4", "notes.txt", "b 3.srt", "song.mp3"})
            touch(dir.filePath(n));
        Playlist p;
        QSignalSpy cur(&p, &Playlist::currentChanged);
        QVERIFY(p.open({dir.filePath("b 2.mkv")}));
        QCOMPARE(p.count(), 4); // the media of the folder, not .txt or .srt
        QCOMPARE(p.current(), dir.filePath("b 2.mkv"));
        QCOMPARE(p.currentIndex(), 1);
        QVERIFY(cur.count() >= 1);
        QVERIFY(p.next());
        QCOMPARE(p.current(), dir.filePath("b 10.mkv"));
        QVERIFY(p.next());
        QCOMPARE(p.current(), dir.filePath("song.mp3"));
        QVERIFY(!p.next());
        QVERIFY(p.previous());
        p.remove(2); // the current one: what took its place plays
        QCOMPARE(p.current(), dir.filePath("song.mp3"));
        p.clear();
        QCOMPARE(p.currentIndex(), -1);
        QVERIFY(!p.open({dir.filePath("missing.mkv"), dir.path()}));
        QVERIFY(p.open({dir.filePath("b 2.mkv")}, false));
        QCOMPARE(p.count(), 1);
    }

    void playlistFiles()
    {
        QTemporaryDir dir;
        QVERIFY(QDir(dir.path()).mkpath("album/cd 2"));
        for (const char *n : {"album/01 one.mp3", "album/02 two.mp3", "album/cd 2/03 three.flac", "album/other.mp3", "film.mkv"})
            touch(dir.filePath(n));
        const auto write = [&](const char *name, const QByteArray &text) {
            QFile f(dir.filePath(name));
            QVERIFY(f.open(QIODevice::WriteOnly));
            f.write(text);
        };
        // An .m3u: comments, a relative path, a Windows-style one, an absolute one, a stream,
        // a missing file and another list, which is not opened.
        write("album/mix.m3u", "\xEF\xBB\xBF#EXTM3U\r\n#EXTINF:123,One\r\n01 one.mp3\r\n\r\ncd 2\\03 three.flac\r\n"
              + dir.filePath("film.mkv").toUtf8() + "\nhttps://example.org/radio\ngone.mp3\nmix.m3u\nfile:///nope.mp3\n");
        QCOMPARE(parseList("#EXTM3U\na.mp3\n\n# note\n b.mp3 \n", false), QStringList({"a.mp3", "b.mp3"}));
        Playlist p;
        QVERIFY(p.open({dir.filePath("album/mix.m3u")}));
        QCOMPARE(p.items(), QStringList({dir.filePath("album/01 one.mp3"), dir.filePath("album/cd 2/03 three.flac"),
                                         dir.filePath("film.mkv"), "https://example.org/radio"}));
        QCOMPARE(p.currentIndex(), 0);
        QVERIFY(p.next());
        QCOMPARE(p.current(), dir.filePath("album/cd 2/03 three.flac"));

        // A .pls: only its FileN lines, in the order written.
        write("album/two.pls", "[playlist]\nNumberOfEntries=2\nFile1=02 two.mp3\nTitle1=Two\nLength1=-1\nfile2=01 one.mp3\nFileX=no.mp3\nVersion=2\n");
        QVERIFY(p.open({dir.filePath("album/two.pls")}));
        QCOMPARE(p.items(), QStringList({dir.filePath("album/02 two.mp3"), dir.filePath("album/01 one.mp3")}));

        // A list of one item plays that item, not its whole folder.
        write("album/single.m3u", "02 two.mp3\n");
        QVERIFY(p.open({dir.filePath("album/single.m3u")}));
        QCOMPARE(p.items(), QStringList({dir.filePath("album/02 two.mp3")}));
        // Added to a queue, a list adds its items.
        p.append({dir.filePath("album/two.pls")});
        QCOMPARE(p.count(), 3);

        // A list naming nothing playable opens nothing and leaves the queue alone.
        write("album/empty.m3u", "#EXTM3U\ngone.mp3\n");
        QVERIFY(!p.open({dir.filePath("album/empty.m3u")}));
        QCOMPARE(p.count(), 3);

        // A streaming manifest is one video: the player reads it.
        write("live.m3u8", "#EXTM3U\n#EXT-X-TARGETDURATION:6\n#EXTINF:6,\nseg0.ts\n");
        bool ok = true;
        QVERIFY(readListFile(dir.filePath("live.m3u8"), &ok).isEmpty());
        QVERIFY(!ok);
        QVERIFY(p.open({dir.filePath("live.m3u8")}));
        QCOMPARE(p.items(), QStringList({dir.filePath("live.m3u8")}));

        // An old list in an 8-bit code page still finds its file.
        touch(dir.filePath("album/caf\u00e9.mp3"));
        write("album/old.m3u", "caf\xE9.mp3\n");
        QVERIFY(p.open({dir.filePath("album/old.m3u")}));
        QCOMPARE(p.items(), QStringList({dir.filePath(QStringLiteral("album/caf\u00e9.mp3"))}));
    }

    void playlistUrls()
    {
        QCOMPARE(Playlist::normalise("https://example.org/v.m3u8"), QString("https://example.org/v.m3u8"));
        QVERIFY(Playlist::normalise("javascript://x").isEmpty());
        QVERIFY(Playlist::normalise("file:///nonexistent/x.mkv").isEmpty());
        Playlist p;
        p.append({"https://example.org/a", "ftp://nope"});
        QCOMPARE(p.count(), 1);
        QCOMPARE(p.currentIndex(), 0);
    }

    void library()
    {
        QTemporaryDir dir;
        touch(dir.filePath("old.mkv"));
        QDir(dir.path()).mkpath("Channel");
        QDir(dir.path()).mkpath(".hidden");
        touch(dir.filePath("Channel/new.opus"));
        touch(dir.filePath(".hidden/secret.mkv"));
        touch(dir.filePath("doc.pdf"));
        touch(dir.filePath("empty.mp4"), "");
        {
            QFile old(dir.filePath("old.mkv"));
            QVERIFY(old.open(QIODevice::ReadWrite));
            QVERIFY(old.setFileTime(QDateTime::currentDateTime().addDays(-3),
                                    QFileDevice::FileModificationTime));
        }
        const QJsonArray items = scanLibrary(dir.path());
        QCOMPARE(items.size(), 2);
        QCOMPARE(items.at(0).toObject().value("name").toString(), QString("new"));
        QCOMPARE(items.at(0).toObject().value("folder").toString(), QString("Channel"));
        QCOMPARE(items.at(0).toObject().value("kind").toString(), QString("audio"));
        QCOMPARE(items.at(1).toObject().value("kind").toString(), QString("video"));
        QVERIFY(scanLibrary(dir.filePath("missing")).isEmpty());
    }

    void tokens()
    {
        QTemporaryDir dir;
        const QString path = dir.filePath("tokens.json");
        QCOMPARE(loadTokens(path).value("present").toBool(), false);
        // half a theme (or a colour that is not one) is no theme
        touch(path, "{\"colors\":{\"bg\":\"#1f1a2b\",\"accent\":\"#b48ead\",\"text\":\"red\"}}");
        QCOMPARE(loadTokens(path).value("present").toBool(), false);
        QString colors;
        for (const char *k : {"bg", "surface", "surface_alt", "overlay", "text", "text_muted", "accent",
                              "accent_text", "border", "success", "warning", "error"})
            colors += QString("\"%1\":\"%2\",").arg(k, QString(k) == "bg" ? "#1f1a2b" : "#b48ead");
        colors.chop(1);
        touch(path, QString("{\"colors\":{%1},\"ui\":{\"radius\":10},\"fonts\":{\"ui\":\"Inter\",\"size\":11}}").arg(colors).toUtf8());
        const QVariantMap t = loadTokens(path);
        QCOMPARE(t.value("present").toBool(), true);
        QCOMPARE(t.value("colors").toMap().value("bg").toString(), QString("#1f1a2b"));
        QCOMPARE(t.value("radius").toInt(), 10);
        QCOMPARE(t.value("fontUi").toString(), QString("Inter"));
    }

    void defaults()
    {
        QTemporaryDir dir;
        const QString user = dir.filePath("mimeapps.list");
        const QString sys = dir.filePath("sys.list");
        touch(sys, "[Default Applications]\nvideo/mp4=vlc.desktop\naudio/mpeg=vlc.desktop;mpv.desktop\n");
        QJsonObject s = defaultStatus(user, {sys});
        QCOMPARE(s.value("default").toBool(), false);
        QCOMPARE(s.value("video").toString(), QString("vlc.desktop"));
        touch(user, "[Added Associations]\ntext/plain=kate.desktop;\n\n[Default Applications]\n"
                    "text/plain=org.kde.kate.desktop\nvideo/mp4=vlc.desktop\n\n[Removed Associations]\n");
        QVERIFY(makeDefault(user).isEmpty());
        s = defaultStatus(user, {sys});
        QCOMPARE(s.value("default").toBool(), true);
        QCOMPARE(s.value("video").toString(), QString(kDesktopId));
        QFile f(user);
        QVERIFY(f.open(QIODevice::ReadOnly));
        const QString text = QString::fromUtf8(f.readAll());
        QVERIFY(text.contains("text/plain=org.kde.kate.desktop"));
        QVERIFY(text.contains("[Added Associations]\ntext/plain=kate.desktop;"));
        QVERIFY(text.contains("[Removed Associations]"));
        QCOMPARE(text.count("video/mp4="), 1);
        // The new lines go inside [Default Applications], before [Removed Associations].
        QVERIFY(text.indexOf("audio/mpeg=") < text.indexOf("[Removed Associations]"));
        // A file without the section gets one.
        QCOMPARE(withDefaults("", {"video/mp4"}, "x.desktop"),
                 QString("[Default Applications]\nvideo/mp4=x.desktop;\n"));
    }
};

QTEST_GUILESS_MAIN(TstCore)
#include "tst_core.moc"

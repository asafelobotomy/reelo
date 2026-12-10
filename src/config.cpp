#include "config.h"

#include <QDir>

namespace reelo {

const QList<Key> &keys()
{
    static const QList<Key> all = {
        {"resume", "bool", true, {}, {},
         "Start a file where you stopped it last time."},
        {"autoplay_next", "bool", true, {}, {},
         "When a file ends, play the next one in its folder."},
        {"keep_awake", "bool", true, {}, {},
         "Keep the screen on while a video plays."},
        {"hwdec", "choice", QStringLiteral("auto"), {"auto", "off"}, {},
         "Decode video on the graphics card when it can."},
        {"subtitles", "choice", QStringLiteral("auto"), {"auto", "off"}, {},
         "Load and show subtitles that match the file."},
        {"sub_lang", "text", QString(), {}, QStringLiteral("^([a-z]{2,3}(,[a-z]{2,3}){0,7})?$"),
         "Preferred subtitle languages, e.g. en,eng."},
        {"audio_lang", "text", QString(), {}, QStringLiteral("^([a-z]{2,3}(,[a-z]{2,3}){0,7})?$"),
         "Preferred audio languages, e.g. ja,jpn."},
        {"library", "text", QStringLiteral("~/Downloads"), {},
         QStringLiteral("^~?/[^\\x00-\\x1f]{0,511}$"),
         "Folder whose newest videos and music the start screen lists (AV Morning Star saves here)."},
    };
    return all;
}

const Key *findKey(const QString &name) { return uqsettings::find(keys(), name); }

QString configPath() { return uqsettings::configPath("REELO_CONFIG", QStringLiteral("reelo")); }

QString stateDir()
{
    return uqsettings::xdgDir("XDG_STATE_HOME", "/.local/state") + "/reelo";
}

} // namespace reelo

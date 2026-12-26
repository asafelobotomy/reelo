// Playlist files (.m3u, .m3u8, .pls): reelo reads the list itself and queues what it names, so
// each item shows in the queue and Next, Previous and "play the next one" work on them. Before,
// the whole list went to the player as one item.
#pragma once

#include <QByteArray>
#include <QString>
#include <QStringList>

namespace reelo {

/// By file extension: .m3u, .m3u8 or .pls.
bool isListFile(const QString &path);

/// The entries of a list's text, as written: paths (maybe relative) and URLs, in order. `pls`
/// reads `FileN=` lines; otherwise every line that is not blank or a `#` comment. Nothing for a
/// streaming manifest (an .m3u8 with `#EXT-X-` lines), which is one video, not a list.
QStringList parseList(const QByteArray &text, bool pls);

/// The entries of the list file at `path`, relative ones made absolute against its folder and
/// "~/" opened. At most 5000 entries from the first 4 MiB. `ok` is false when the file can't be
/// read or is a streaming manifest: play it as it is then.
QStringList readListFile(const QString &path, bool *ok = nullptr);

} // namespace reelo

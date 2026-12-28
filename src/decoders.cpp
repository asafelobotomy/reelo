#include "decoders.h"

#include <QDir>
#include <QFile>
#include <QLibrary>
#include <QList>

#include <fcntl.h>
#include <unistd.h>

namespace reelo {

static constexpr int kDecode = 1;   // VAEntrypointVLD
static constexpr int kMost = 256;   // more profiles or entry points than this is no real answer

namespace {
// The few libva calls this needs. Status 0 is success; a VADisplay is a plain pointer.
struct Va {
    using Display = void *;
    Display (*getDisplay)(int);
    int (*initialize)(Display, int *, int *);
    int (*terminate)(Display);
    int (*maxProfiles)(Display);
    int (*maxEntrypoints)(Display);
    int (*queryProfiles)(Display, int *, int *);
    int (*queryEntrypoints)(Display, int, int *, int *);
    void *(*setInfo)(Display, void *, void *);
    void *(*setError)(Display, void *, void *);

    bool load()
    {
        QLibrary drm(QStringLiteral("va-drm"), 2), va(QStringLiteral("va"), 2);
        const auto get = [](QLibrary &lib, const char *name, auto *fn) {
            *fn = reinterpret_cast<std::remove_pointer_t<decltype(fn)>>(lib.resolve(name));
            return *fn != nullptr;
        };
        return get(drm, "vaGetDisplayDRM", &getDisplay) && get(va, "vaInitialize", &initialize)
            && get(va, "vaTerminate", &terminate) && get(va, "vaMaxNumProfiles", &maxProfiles)
            && get(va, "vaMaxNumEntrypoints", &maxEntrypoints)
            && get(va, "vaQueryConfigProfiles", &queryProfiles)
            && get(va, "vaQueryConfigEntrypoints", &queryEntrypoints)
            && get(va, "vaSetInfoCallback", &setInfo) && get(va, "vaSetErrorCallback", &setError);
    }
};
} // namespace

QSet<int> cardDecodes(const QString &node)
{
    Va va;
    if (node.isEmpty() || !va.load())
        return {};
    const int fd = ::open(QFile::encodeName(node).constData(), O_RDWR | O_CLOEXEC);
    if (fd < 0)
        return {};
    QSet<int> found;
    if (Va::Display d = va.getDisplay(fd)) {
        // A card without a driver is an ordinary answer, not something to print.
        va.setInfo(d, nullptr, nullptr);
        va.setError(d, nullptr, nullptr);
        int major = 0, minor = 0;
        if (va.initialize(d, &major, &minor) == 0) {
            const int most = va.maxProfiles(d), each = va.maxEntrypoints(d);
            if (most > 0 && most <= kMost && each > 0 && each <= kMost) {
                QList<int> profiles(most), points(each);
                int n = 0;
                if (va.queryProfiles(d, profiles.data(), &n) != 0)
                    n = 0;
                for (int i = 0; i < qMin(n, most); ++i) {
                    int m = 0;
                    if (va.queryEntrypoints(d, profiles.at(i), points.data(), &m) == 0
                        && points.first(qBound(0, m, each)).contains(kDecode))
                        found.insert(profiles.at(i));
                }
            }
        }
        va.terminate(d);
    }
    ::close(fd);
    return found;
}

QString firstRenderNode()
{
    const QDir dri(QStringLiteral("/dev/dri"));
    const QStringList nodes = dri.entryList({QStringLiteral("renderD*")}, QDir::System, QDir::Name);
    return nodes.isEmpty() ? QString() : dri.filePath(nodes.first());
}

QString formatSort(const QSet<int> &profiles)
{
    if (profiles.contains(VaAv1))
        return {};
    // `vcodec:vp9` puts what yt-dlp ranks above VP9 behind it.
    QString best;
    if (profiles.contains(VaVp9Ten))
        best = QStringLiteral("vp9.2");
    else if (profiles.contains(VaVp9))
        best = QStringLiteral("vp9");
    else if (profiles.contains(VaHevcMain))
        best = QStringLiteral("h265");
    else if (profiles.contains(VaH264High) || profiles.contains(VaH264Main) || profiles.contains(VaH264Baseline))
        best = QStringLiteral("h264");
    if (best.isEmpty())
        return {};
    // What yt-dlp sorts by before the codec stays before it: language, size, frame rate, HDR.
    return QStringLiteral("lang,quality,res,fps,hdr:12,vcodec:") + best;
}

} // namespace reelo

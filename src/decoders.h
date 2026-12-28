// What a graphics card can decode, asked through VA-API, so that video pages are fetched in a
// codec it takes. Without a word yt-dlp picks AV1 where a site has it; cards from before about
// 2021 can't decode that, and the processor would have to.
// libva is loaded when asked, not linked: without it nothing is known and yt-dlp decides.
#pragma once

#include <QSet>
#include <QString>

namespace reelo {

/// libva's numbers (VAProfile) for the codecs this looks at.
enum VaProfile { VaH264Main = 6, VaH264High = 7, VaH264Baseline = 13, VaHevcMain = 17,
                 VaVp9 = 19, VaVp9Ten = 21, VaAv1 = 32 };

/// The profiles the card at `node` (/dev/dri/renderD128) decodes; empty when it can't be asked.
QSet<int> cardDecodes(const QString &node);
/// The machine's first render node, for a window that can't say which card draws it.
QString firstRenderNode();
/// yt-dlp's `--format-sort` for a card that decodes `profiles`: its own order, with the codecs
/// the card lacks last among videos of the same size. "" to leave yt-dlp's order alone: the card
/// decodes AV1, or nothing is known about it.
QString formatSort(const QSet<int> &profiles);

} // namespace reelo

#pragma once

#include <QString>

namespace reelo {

// The render node (/dev/dri/renderD128) of the card the current OpenGL context draws on: on a
// computer with two, that is the one mpv can hand decoded frames to. "" without EGL, or for a
// card that has none (drawn by the processor).
QString renderNode();

} // namespace reelo

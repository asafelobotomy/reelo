#include "rendernode.h"

#include <QOpenGLContext>

namespace reelo {

QString renderNode()
{
    QOpenGLContext *ctx = QOpenGLContext::currentContext();
    auto *egl = ctx ? ctx->nativeInterface<QNativeInterface::QEGLContext>() : nullptr;
    if (!egl)
        return {};
    // EGL_EXT_device_query and EGL_EXT_device_drm_render_node.
    constexpr int kDevice = 0x322C, kRenderNodeFile = 0x3377;
    const auto query = reinterpret_cast<unsigned (*)(void *, int, intptr_t *)>(
        ctx->getProcAddress("eglQueryDisplayAttribEXT"));
    const auto text = reinterpret_cast<const char *(*)(void *, int)>(
        ctx->getProcAddress("eglQueryDeviceStringEXT"));
    intptr_t device = 0;
    if (!query || !text || !query(egl->display(), kDevice, &device) || !device)
        return {};
    return QString::fromLocal8Bit(text(reinterpret_cast<void *>(device), kRenderNodeFile));
}

} // namespace reelo

// mpv's property values as Qt's.
#pragma once

#include <QVariant>

#include <mpv/client.h>

namespace reelo {

QVariant fromNode(const mpv_node &n);

} // namespace reelo

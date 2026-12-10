// reelo's settings: one JSON file (~/.config/reelo/config.json) that the window, the CLI
// (`reelo config ...`) and uQ Settings' page all read and write. Only known keys with valid
// values are ever written; a bad or missing file means the defaults.
#pragma once

#include "uqsettings.h"

#include <QJsonObject>
#include <QString>
#include <QStringList>

namespace reelo {

using Key = uqsettings::Key;

/// Every setting, in the order the page and `config show` list them.
const QList<Key> &keys();
const Key *findKey(const QString &name);

/// $REELO_CONFIG, else $XDG_CONFIG_HOME/reelo/config.json, else ~/.config/reelo/config.json.
QString configPath();
/// $XDG_STATE_HOME/reelo (resume positions and the like), else ~/.local/state/reelo.
QString stateDir();

class Config : public uqsettings::Settings {
public:
    explicit Config(QString path = configPath()) : Settings(keys(), std::move(path)) {}
};

} // namespace reelo

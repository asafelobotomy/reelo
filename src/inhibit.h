// Keeps the screen on while a video plays. Asked through the desktop portal first
// (org.freedesktop.portal.Inhibit, idle): uQ answers it and holds off dimming, the lock,
// screens off and suspend, and so do GNOME and KDE. Where no portal answers, the older
// org.freedesktop.ScreenSaver is asked instead. Nothing blocks: both are asked in the background.
#pragma once

#include <QObject>
#include <QString>

class QDBusPendingCallWatcher;

namespace reelo {

class Inhibitor : public QObject {
    Q_OBJECT
public:
    using QObject::QObject;
    ~Inhibitor() override;
    /// Whether the screen should be kept on from now. Safe to call often.
    void set(bool on);
    /// "portal", "screensaver" or "" while nothing is held (for the tests and the log).
    QString held() const;

private:
    void ask();
    void askScreenSaver();
    void release();

    bool m_want = false;
    bool m_asking = false;
    QString m_request;   // the portal's request, closed to let go
    uint m_cookie = 0;   // ScreenSaver's cookie
    bool m_saver = false;
};

} // namespace reelo

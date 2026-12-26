#include "inhibit.h"

#include <QDBusConnection>
#include <QDBusMessage>
#include <QDBusObjectPath>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <QVariantMap>

namespace reelo {

namespace {
const QString kPortal = QStringLiteral("org.freedesktop.portal.Desktop");
const QString kSaver = QStringLiteral("org.freedesktop.ScreenSaver");
constexpr uint kIdle = 8;   // the portal's flag for "the session going idle"
constexpr int kWaitMs = 5000;
} // namespace

Inhibitor::~Inhibitor()
{
    m_want = false;
    release();
}

QString Inhibitor::held() const
{
    return !m_request.isEmpty() ? QStringLiteral("portal") : m_saver ? QStringLiteral("screensaver") : QString();
}

void Inhibitor::set(bool on)
{
    m_want = on;
    if (m_asking)
        return;   // the answer on its way looks at m_want
    if (on && held().isEmpty())
        ask();
    else if (!on)
        release();
}

void Inhibitor::ask()
{
    QDBusConnection bus = QDBusConnection::sessionBus();
    if (!bus.isConnected())
        return;
    QDBusMessage m = QDBusMessage::createMethodCall(kPortal, QStringLiteral("/org/freedesktop/portal/desktop"),
                                                    QStringLiteral("org.freedesktop.portal.Inhibit"),
                                                    QStringLiteral("Inhibit"));
    m << QString() << kIdle << QVariantMap{{QStringLiteral("reason"), tr("Playing a video")}};
    m_asking = true;
    auto *w = new QDBusPendingCallWatcher(bus.asyncCall(m, kWaitMs), this);
    connect(w, &QDBusPendingCallWatcher::finished, this, [this](QDBusPendingCallWatcher *done) {
        done->deleteLater();
        const QDBusPendingReply<QDBusObjectPath> r = *done;
        if (r.isError() && m_want) {
            askScreenSaver();   // no portal here, or one without Inhibit
            return;
        }
        if (r.isError()) {
            m_asking = false;
            return;
        }
        m_asking = false;
        m_request = r.value().path();
        if (!m_want)
            release();
    });
}

void Inhibitor::askScreenSaver()
{
    QDBusMessage m = QDBusMessage::createMethodCall(kSaver, QStringLiteral("/org/freedesktop/ScreenSaver"), kSaver,
                                                    QStringLiteral("Inhibit"));
    m << QStringLiteral("reelo") << tr("Playing a video");
    auto *w = new QDBusPendingCallWatcher(QDBusConnection::sessionBus().asyncCall(m, kWaitMs), this);
    connect(w, &QDBusPendingCallWatcher::finished, this, [this](QDBusPendingCallWatcher *done) {
        done->deleteLater();
        m_asking = false;
        const QDBusPendingReply<uint> r = *done;
        if (r.isError())
            return;   // nothing on the bus to ask; the next change of playback tries again
        m_cookie = r.value();
        m_saver = true;
        if (!m_want)
            release();
    });
}

void Inhibitor::release()
{
    QDBusConnection bus = QDBusConnection::sessionBus();
    if (!m_request.isEmpty()) {
        bus.call(QDBusMessage::createMethodCall(kPortal, m_request, QStringLiteral("org.freedesktop.portal.Request"),
                                                QStringLiteral("Close")),
                 QDBus::NoBlock);
        m_request.clear();
    }
    if (m_saver) {
        QDBusMessage m = QDBusMessage::createMethodCall(kSaver, QStringLiteral("/org/freedesktop/ScreenSaver"), kSaver,
                                                        QStringLiteral("UnInhibit"));
        m << m_cookie;
        bus.call(m, QDBus::NoBlock);
        m_saver = false;
        m_cookie = 0;
    }
}

} // namespace reelo

// Keep-awake: the portal is asked first and its request closed to let go; without a portal the
// ScreenSaver service is asked. Both are stand-ins on this test's own session bus.
#include "inhibit.h"

#include <QCoreApplication>
#include <QDBusConnection>
#include <QDBusObjectPath>
#include <QTest>
#include <QVariantMap>

class FakeRequest : public QObject {
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "org.freedesktop.portal.Request")
public:
    int closed = 0;
public slots:
    void Close() { ++closed; }
};

class FakePortal : public QObject {
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "org.freedesktop.portal.Inhibit")
public:
    int asked = 0;
    uint flags = 0;
    QString reason;
public slots:
    QDBusObjectPath Inhibit(const QString &, uint f, const QVariantMap &options)
    {
        ++asked;
        flags = f;
        reason = options.value(QStringLiteral("reason")).toString();
        return QDBusObjectPath(QStringLiteral("/org/freedesktop/portal/desktop/request/test/1"));
    }
};

class FakeSaver : public QObject {
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "org.freedesktop.ScreenSaver")
public:
    int asked = 0;
    QList<uint> released;
public slots:
    uint Inhibit(const QString &, const QString &)
    {
        ++asked;
        return 41 + asked;
    }
    void UnInhibit(uint cookie) { released.append(cookie); }
};

class TstInhibit : public QObject {
    Q_OBJECT
    QDBusConnection bus = QDBusConnection::sessionBus();
    const QString portalName = QStringLiteral("org.freedesktop.portal.Desktop");
    const QString saverName = QStringLiteral("org.freedesktop.ScreenSaver");

private slots:
    void initTestCase()
    {
        if (!bus.isConnected())
            QSKIP("no session bus");
        // Never the desktop's own services: only on a bus where the names are free.
        if (!bus.registerService(saverName))
            QSKIP("org.freedesktop.ScreenSaver is taken: not a bus of this test's own");
    }

    void thePortalIsAskedFirstAndItsRequestClosed()
    {
        FakePortal portal;
        FakeRequest request;
        FakeSaver saver;
        QVERIFY(bus.registerService(portalName));
        QVERIFY(bus.registerObject(QStringLiteral("/org/freedesktop/portal/desktop"), &portal, QDBusConnection::ExportAllSlots));
        QVERIFY(bus.registerObject(QStringLiteral("/org/freedesktop/portal/desktop/request/test/1"), &request,
                                   QDBusConnection::ExportAllSlots));
        QVERIFY(bus.registerObject(QStringLiteral("/org/freedesktop/ScreenSaver"), &saver, QDBusConnection::ExportAllSlots));

        reelo::Inhibitor in;
        in.set(true);
        in.set(true);   // playback changes call it often: still one request
        QTRY_COMPARE(in.held(), QStringLiteral("portal"));
        QCOMPARE(portal.asked, 1);
        QCOMPARE(portal.flags, 8u);   // idle
        QVERIFY(!portal.reason.isEmpty());
        QCOMPARE(saver.asked, 0);

        in.set(false);
        QCOMPARE(in.held(), QString());
        QTRY_COMPARE(request.closed, 1);

        // Paused before the portal has answered: the request is closed as soon as it comes.
        in.set(true);
        in.set(false);
        QTRY_COMPARE(request.closed, 2);
        QCOMPARE(in.held(), QString());
        QCOMPARE(portal.asked, 2);

        bus.unregisterObject(QStringLiteral("/org/freedesktop/portal/desktop"));
        bus.unregisterObject(QStringLiteral("/org/freedesktop/portal/desktop/request/test/1"));
        bus.unregisterObject(QStringLiteral("/org/freedesktop/ScreenSaver"));
        QVERIFY(bus.unregisterService(portalName));
    }

    void withoutAPortalTheScreenSaverIsAsked()
    {
        FakeSaver saver;
        QVERIFY(bus.registerObject(QStringLiteral("/org/freedesktop/ScreenSaver"), &saver, QDBusConnection::ExportAllSlots));
        {
            reelo::Inhibitor in;
            in.set(true);
            QTRY_COMPARE(in.held(), QStringLiteral("screensaver"));
            QCOMPARE(saver.asked, 1);
        }   // let go when the player goes away
        QTRY_COMPARE(saver.released, QList<uint>{42});
        bus.unregisterObject(QStringLiteral("/org/freedesktop/ScreenSaver"));
    }

    void withNothingToAskItTriesAgainLater()
    {
        QVERIFY(bus.unregisterService(saverName));
        reelo::Inhibitor in;
        in.set(true);
        QTest::qWait(300);
        QCOMPARE(in.held(), QString());
        FakeSaver saver;
        QVERIFY(bus.registerService(saverName));
        QVERIFY(bus.registerObject(QStringLiteral("/org/freedesktop/ScreenSaver"), &saver, QDBusConnection::ExportAllSlots));
        in.set(true);
        QTRY_COMPARE(in.held(), QStringLiteral("screensaver"));
        bus.unregisterObject(QStringLiteral("/org/freedesktop/ScreenSaver"));
    }
};

QTEST_GUILESS_MAIN(TstInhibit)
#include "tst_inhibit.moc"

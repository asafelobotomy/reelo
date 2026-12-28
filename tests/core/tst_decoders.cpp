// Asking a card what it decodes (a stand-in libva, fakeva.c) and yt-dlp's order for it.
#include "decoders.h"

#include <QTest>

using namespace reelo;

class TestDecoders : public QObject {
    Q_OBJECT
private slots:
    void asksTheCard()
    {
        // Any file that opens will do for the stand-in's card. 10 is an encoder, 1 a decoder.
        const QString node = QStringLiteral("/dev/null");
        qputenv("FAKE_VA", "-1:10 6:1 7:6 7:1 19:1 21:1 32:6");
        QCOMPARE(cardDecodes(node), QSet<int>({VaH264Main, VaH264High, VaVp9, VaVp9Ten}));   // AV1 encodes only
        qputenv("FAKE_VA", "");
        QVERIFY(cardDecodes(node).isEmpty());
        qputenv("FAKE_VA", "fail");
        QVERIFY(cardDecodes(node).isEmpty());
        qputenv("FAKE_VA", "6:1");
        QVERIFY(cardDecodes(QStringLiteral("/nonexistent")).isEmpty());
        QVERIFY(cardDecodes(QString()).isEmpty());
    }
    void order()
    {
        const QString before = QStringLiteral("lang,quality,res,fps,hdr:12,vcodec:");
        // As read from a UHD 630 (iHD) and a GTX 1060 (NVDEC): no AV1 on either.
        QCOMPARE(formatSort({0, 1, 6, 7, 8, 9, 10, 12, 13, 14, 17, 18, 19, 21}), before + "vp9.2");
        QCOMPARE(formatSort({0, 1, 6, 7, 8, 9, 10, 12, 13, 17, 18, 19, 23}), before + "vp9");
        QCOMPARE(formatSort({VaH264Main, VaH264High, VaHevcMain}), before + "h265");
        QCOMPARE(formatSort({VaH264High}), before + "h264");
        QCOMPARE(formatSort({VaH264High, VaVp9, VaAv1}), QString());
        QCOMPARE(formatSort({}), QString());
        QCOMPARE(formatSort({0, 1}), QString());   // MPEG-2 only: no site sends it
    }
};

QTEST_GUILESS_MAIN(TestDecoders)
#include "tst_decoders.moc"

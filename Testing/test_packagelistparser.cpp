#include <QtTest>

#include "src/packagelistparser.h"

class PackageListParserTest : public QObject
{
    Q_OBJECT

private slots:
    void missingVersionDoesNotBleedIntoNextStanza()
    {
        const auto packages = PackageListParser::parse(
            "Package: first\nVersion: 1\nDescription: old\n\n"
            "Package: missing-version\nDescription: skipped\n\n"
            "Package: second\nVersion: 2\nDescription: new\n");
        QCOMPARE(packages.value("first").version, QString("1"));
        QVERIFY(!packages.contains("missing-version"));
        QCOMPARE(packages.value("second").version, QString("2"));
    }

    void finalStanzaIsKeptWithoutDescription()
    {
        const auto packages = PackageListParser::parse("Package: final\nVersion: 3\n");
        QCOMPARE(packages.value("final").version, QString("3"));
    }

    void continuationLinesAndInvalidStanzasStayIsolated()
    {
        const auto packages = PackageListParser::parse(
            "Package: libstdc++6\r\nVersion: 1:14.2-3\r\nDescription: Runtime library for C++\r\n"
            " Package: example\r\n Version: 0\r\n Description: example text\r\n\r\n"
            "Package: -invalid\r\nVersion: 99\r\nDescription: ignored\r\n\r\n"
            "Package: libfoo1.2\r\nVersion: 2.0~rc1");

        QCOMPARE(packages.size(), 2);
        QCOMPARE(packages.value("libstdc++6").version, QString("1:14.2-3"));
        QCOMPARE(packages.value("libstdc++6").description, QString("Runtime library for C++"));
        QCOMPARE(packages.value("libfoo1.2").version, QString("2.0~rc1"));
        QVERIFY(packages.value("libfoo1.2").description.isEmpty());
    }

    void invalidPackageNamesAreSkipped()
    {
        const auto packages = PackageListParser::parse("Package: BAD!\nVersion: 1\nDescription: bad\n");
        QVERIFY(packages.isEmpty());
    }
};

QTEST_GUILESS_MAIN(PackageListParserTest)
#include "test_packagelistparser.moc"

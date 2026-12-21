#include "Fw/Test/UnitTest.hpp"
#include "Os/Os.hpp"
#include "OsalProbeTester.hpp"

TEST(Nominal, File) {
    COMMENT("FILE_ commands run the Os::File calls and report each status");
    REQUIREMENT("FPRIMEAPP-OSALPROBE-001");
    FPrimeApp::OsalProbeTester tester;
    tester.testFile();
}

TEST(Nominal, Directory) {
    COMMENT("DIR_ commands run the Os::Directory calls and report each status");
    REQUIREMENT("FPRIMEAPP-OSALPROBE-002");
    FPrimeApp::OsalProbeTester tester;
    tester.testDirectory();
}

TEST(Nominal, FileSystem) {
    COMMENT("FS_OP runs each Os::FileSystem operation and reports its status and value");
    REQUIREMENT("FPRIMEAPP-OSALPROBE-003");
    FPrimeApp::OsalProbeTester tester;
    tester.testFileSystem();
}

TEST(Nominal, OsalObjects) {
    COMMENT("REPORT_OSAL_OBJECTS reports the counts of the object counter");
    REQUIREMENT("FPRIMEAPP-OSALPROBE-004");
    FPrimeApp::OsalProbeTester tester;
    tester.testOsalObjects();
}

TEST(OffNominal, Validation) {
    COMMENT("Arguments that Os would assert on are refused with VALIDATION_ERROR");
    REQUIREMENT("FPRIMEAPP-OSALPROBE-005");
    FPrimeApp::OsalProbeTester tester;
    tester.testValidation();
}

int main(int argc, char** argv) {
    Os::init();
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

#include "FatalTriggerTester.hpp"
#include "Fw/Test/UnitTest.hpp"

TEST(Nominal, TriggerFatal) {
    COMMENT("TRIGGER_FATAL raises the FatalTriggered FATAL event once and responds OK");
    REQUIREMENT("FPRIMEAPP-FATALTRIGGER-001");
    FPrimeApp::FatalTriggerTester tester;
    tester.testTriggerFatal();
}

TEST(Nominal, TriggerAssert) {
    COMMENT("TRIGGER_ASSERT fails one FW_ASSERT carrying the commanded value");
    REQUIREMENT("FPRIMEAPP-FATALTRIGGER-002");
    FPrimeApp::FatalTriggerTester tester;
    tester.testTriggerAssert();
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

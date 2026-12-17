#include "FatalTriggerTester.hpp"
#include "Fw/Test/UnitTest.hpp"

TEST(Nominal, TriggerFatal) {
    COMMENT("TRIGGER_FATAL raises the FatalTriggered FATAL event once and responds OK");
    REQUIREMENT("FPRIMEAPP-FATALTRIGGER-001");
    FPrimeApp::FatalTriggerTester tester;
    tester.testTriggerFatal();
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

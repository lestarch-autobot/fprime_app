#include "FatalTriggerTester.hpp"

namespace FPrimeApp {

FatalTriggerTester ::FatalTriggerTester()
    : FatalTriggerGTestBase("FatalTriggerTester", FatalTriggerTester::MAX_HISTORY_SIZE), component("FatalTrigger") {
    this->initComponents();
    this->connectPorts();
}

FatalTriggerTester ::~FatalTriggerTester() {}

void FatalTriggerTester ::testTriggerFatal() {
    const U32 cmdSeq = 42;
    this->sendCmd_TRIGGER_FATAL(0, cmdSeq);
    ASSERT_EVENTS_SIZE(1);
    ASSERT_EVENTS_FatalTriggered_SIZE(1);
    ASSERT_CMD_RESPONSE_SIZE(1);
    ASSERT_CMD_RESPONSE(0, FatalTrigger::OPCODE_TRIGGER_FATAL, cmdSeq, Fw::CmdResponse::OK);
}

}  // namespace FPrimeApp

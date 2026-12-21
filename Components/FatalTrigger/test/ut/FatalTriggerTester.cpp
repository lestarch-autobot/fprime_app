#include "FatalTriggerTester.hpp"
#include "Fw/Test/UnitTestAssert.hpp"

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

void FatalTriggerTester ::testTriggerAssert() {
    const U32 cmdSeq = 43;
    const U32 value = 0x5A5A1234;
    // Records the failed assertion and returns, where the flight hook does not
    Test::UnitTestAssert hook;
    hook.registerHook();
    this->sendCmd_TRIGGER_ASSERT(0, cmdSeq, value);
    hook.deregisterHook();

    ASSERT_TRUE(hook.assertFailed());
    Test::UnitTestAssert::File file = Test::UnitTestAssert::fileInit;
    FwSizeType lineNo = 0;
    FwSizeType numArgs = 0;
    FwAssertArgType args[6] = {0, 0, 0, 0, 0, 0};
    hook.retrieveAssert(file, lineNo, numArgs, args[0], args[1], args[2], args[3], args[4], args[5]);
    ASSERT_EQ(numArgs, 1U);
    ASSERT_EQ(args[0], static_cast<FwAssertArgType>(value));
    // No event of its own: the deployment turns the failed assertion into a FATAL
    ASSERT_EVENTS_SIZE(0);
    ASSERT_CMD_RESPONSE_SIZE(1);
    ASSERT_CMD_RESPONSE(0, FatalTrigger::OPCODE_TRIGGER_ASSERT, cmdSeq, Fw::CmdResponse::EXECUTION_ERROR);
}

}  // namespace FPrimeApp

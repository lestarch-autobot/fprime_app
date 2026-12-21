#include "Components/FatalTrigger/FatalTrigger.hpp"
#include "Fw/Types/Assert.hpp"

namespace FPrimeApp {

FatalTrigger ::FatalTrigger(const char* const compName) : FatalTriggerComponentBase(compName) {}

FatalTrigger ::~FatalTrigger() {}

void FatalTrigger ::TRIGGER_FATAL_cmdHandler(FwOpcodeType opCode, U32 cmdSeq) {
    this->log_FATAL_FatalTriggered();
    this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::OK);
}

void FatalTrigger ::TRIGGER_ASSERT_cmdHandler(FwOpcodeType opCode, U32 cmdSeq, U32 value) {
    FW_ASSERT(0, static_cast<FwAssertArgType>(value));
    // Reached only when the assertion hook returns or assertions are compiled out
    this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::EXECUTION_ERROR);
}

}  // namespace FPrimeApp

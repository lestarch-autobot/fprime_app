#include "Components/FatalTrigger/FatalTrigger.hpp"

namespace FPrimeApp {

FatalTrigger ::FatalTrigger(const char* const compName) : FatalTriggerComponentBase(compName) {}

FatalTrigger ::~FatalTrigger() {}

void FatalTrigger ::TRIGGER_FATAL_cmdHandler(FwOpcodeType opCode, U32 cmdSeq) {
    this->log_FATAL_FatalTriggered();
    this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::OK);
}

}  // namespace FPrimeApp

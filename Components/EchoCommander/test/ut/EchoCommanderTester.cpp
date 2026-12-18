#include "EchoCommanderTester.hpp"

#include <cstring>

namespace FPrimeApp {

const ComCfg::Apid::T EchoCommanderTester::CMD_APID;

EchoCommanderTester ::EchoCommanderTester()
    : EchoCommanderGTestBase("EchoCommanderTester", EchoCommanderTester::MAX_HISTORY_SIZE), component("EchoCommander") {
    this->initComponents();
    this->connectPorts();
    this->component.configure(CMD_APID);
}

EchoCommanderTester ::~EchoCommanderTester() {}

// ----------------------------------------------------------------------
// Helpers
// ----------------------------------------------------------------------

Fw::Buffer EchoCommanderTester ::tickUntilCommand() {
    const U32 before = this->fromPortHistory_cfsCommandOut->size();
    for (U32 i = 0; i < ECHO_COMMANDER_TICKS_PER_COMMAND; i++) {
        this->invoke_to_run(0, 0);
    }
    EXPECT_EQ(this->fromPortHistory_cfsCommandOut->size(), before + 1);
    return this->fromPortHistory_cfsCommandOut->at(before).data;
}

Fw::Buffer EchoCommanderTester ::sendAndReturnCommand() {
    Fw::Buffer command = this->tickUntilCommand();
    ComCfg::FrameContext context = this->fromPortHistory_cfsCommandOut->at(0).context;
    this->invoke_to_cfsCommandReturnIn(0, command, context);
    this->clearHistory();
    return command;
}

void EchoCommanderTester ::deliverEcho(const Fw::Buffer& command, bool corrupt, FwSizeType truncateBy) {
    const FwSizeType size = command.getSize() - truncateBy;
    FW_ASSERT(size <= sizeof(this->m_telemetryStorage), static_cast<FwAssertArgType>(size));
    (void)std::memcpy(this->m_telemetryStorage, command.getData(), size);
    if (corrupt && (size > 0)) {
        this->m_telemetryStorage[size - 1] = static_cast<U8>(~this->m_telemetryStorage[size - 1]);
    }
    Fw::Buffer telemetry(this->m_telemetryStorage, static_cast<Fw::Buffer::SizeType>(size));
    this->invoke_to_cfsTelemetryIn(0, ComCfg::Apid::RAW_ECHO_TLM, FPrimeCfs::CfsTime(0, 0), telemetry);
}

// ----------------------------------------------------------------------
// Tests
// ----------------------------------------------------------------------

void EchoCommanderTester ::testPeriodicCommand() {
    // No command before the tenth tick
    for (U32 i = 0; i < ECHO_COMMANDER_TICKS_PER_COMMAND - 1; i++) {
        this->invoke_to_run(0, 0);
    }
    ASSERT_from_cfsCommandOut_SIZE(0);
    ASSERT_EVENTS_SIZE(0);

    this->invoke_to_run(0, 0);
    ASSERT_from_cfsCommandOut_SIZE(1);
    Fw::Buffer command = this->fromPortHistory_cfsCommandOut->at(0).data;
    ComCfg::FrameContext context = this->fromPortHistory_cfsCommandOut->at(0).context;
    ASSERT_GE(command.getSize(), 1u);
    ASSERT_LE(command.getSize(), static_cast<Fw::Buffer::SizeType>(ECHO_COMMANDER_MAX_PAYLOAD));
    ASSERT_EQ(context.get_apid(), CMD_APID);
    ASSERT_EQ(context.get_functionCode(), EchoCommander::ECHO_FUNCTION_CODE);
    ASSERT_EVENTS_SIZE(1);
    ASSERT_EVENTS_CommandSent_SIZE(1);
    ASSERT_EVENTS_CommandSent(0, 1, static_cast<U32>(command.getSize()), command.getData()[0]);
    ASSERT_TLM_CommandsSent_SIZE(1);
    ASSERT_TLM_CommandsSent(0, 1);

    // Payloads differ between commands (random), and the sequence advances
    this->invoke_to_cfsCommandReturnIn(0, command, context);
    this->deliverEcho(command, false);
    this->clearHistory();
    Fw::Buffer second = this->tickUntilCommand();
    ASSERT_EVENTS_CommandSent(0, 2, static_cast<U32>(second.getSize()), second.getData()[0]);
    ASSERT_TLM_CommandsSent(0, 2);
}

void EchoCommanderTester ::testEchoMatched() {
    Fw::Buffer command = this->sendAndReturnCommand();

    this->deliverEcho(command, false);
    ASSERT_from_bufferReturnOut_SIZE(1);
    ASSERT_EQ(this->fromPortHistory_bufferReturnOut->at(0).fwBuffer.getData(), this->m_telemetryStorage);
    ASSERT_EVENTS_SIZE(1);
    ASSERT_EVENTS_EchoMatched_SIZE(1);
    ASSERT_EVENTS_EchoMatched(0, 1, static_cast<U32>(command.getSize()));
    ASSERT_TLM_EchoesMatched_SIZE(1);
    ASSERT_TLM_EchoesMatched(0, 1);
    ASSERT_TLM_EchoMismatches_SIZE(0);
}

void EchoCommanderTester ::testEchoMismatch() {
    Fw::Buffer command = this->sendAndReturnCommand();

    this->deliverEcho(command, true);
    ASSERT_from_bufferReturnOut_SIZE(1);
    ASSERT_EVENTS_SIZE(1);
    ASSERT_EVENTS_EchoMismatch_SIZE(1);
    ASSERT_EVENTS_EchoMismatch(0, 1, static_cast<U32>(command.getSize()), static_cast<U32>(command.getSize()));
    ASSERT_TLM_EchoMismatches_SIZE(1);
    ASSERT_TLM_EchoMismatches(0, 1);
    ASSERT_TLM_EchoesMatched_SIZE(0);

    // A second echo for the same command is unexpected (the command is no longer outstanding)
    this->clearHistory();
    this->deliverEcho(command, false);
    ASSERT_EVENTS_EchoUnexpected_SIZE(1);
}

void EchoCommanderTester ::testEchoUnexpected() {
    U8 bytes[3] = {0x11, 0x22, 0x33};
    Fw::Buffer telemetry(bytes, sizeof(bytes));
    this->invoke_to_cfsTelemetryIn(0, ComCfg::Apid::RAW_ECHO_TLM, FPrimeCfs::CfsTime(0, 0), telemetry);
    ASSERT_from_bufferReturnOut_SIZE(1);
    ASSERT_EQ(this->fromPortHistory_bufferReturnOut->at(0).fwBuffer.getData(), bytes);
    ASSERT_EVENTS_SIZE(1);
    ASSERT_EVENTS_EchoUnexpected_SIZE(1);
    ASSERT_EVENTS_EchoUnexpected(0, sizeof(bytes));
    ASSERT_TLM_EchoesUnexpected_SIZE(1);
    ASSERT_TLM_EchoesUnexpected(0, 1);
}

void EchoCommanderTester ::testEchoTimeout() {
    Fw::Buffer command = this->sendAndReturnCommand();

    // No echo arrives: the next command reports the timeout and is still sent
    this->tickUntilCommand();
    ASSERT_EVENTS_SIZE(2);
    ASSERT_EVENTS_EchoTimeout_SIZE(1);
    ASSERT_EVENTS_EchoTimeout(0, 1);
    ASSERT_EVENTS_CommandSent_SIZE(1);
    ASSERT_TLM_EchoTimeouts_SIZE(1);
    ASSERT_TLM_EchoTimeouts(0, 1);
}

void EchoCommanderTester ::testCommandBusy() {
    this->tickUntilCommand();
    this->clearHistory();

    // Command buffer not returned by the bridge: the next command is skipped
    for (U32 i = 0; i < ECHO_COMMANDER_TICKS_PER_COMMAND; i++) {
        this->invoke_to_run(0, 0);
    }
    ASSERT_from_cfsCommandOut_SIZE(0);
    ASSERT_EVENTS_SIZE(1);
    ASSERT_EVENTS_CommandBusy_SIZE(1);
    ASSERT_TLM_CommandsBusy_SIZE(1);
    ASSERT_TLM_CommandsBusy(0, 1);
}

void EchoCommanderTester ::testEchoTruncated() {
    Fw::Buffer command = this->sendAndReturnCommand();
    // Same leading bytes, one byte short: sizes differ, so it is a mismatch
    this->deliverEcho(command, false, 1);
    ASSERT_EVENTS_EchoMismatch_SIZE(1);
    ASSERT_EVENTS_EchoMismatch(0, 1, static_cast<U32>(command.getSize()), static_cast<U32>(command.getSize() - 1));
    ASSERT_TLM_EchoMismatches(0, 1);
    ASSERT_EVENTS_EchoMatched_SIZE(0);
}

void EchoCommanderTester ::testParameterPeriod() {
    // Loaded from the parameter database at start-up
    this->paramSet_TICKS_PER_COMMAND(3, Fw::ParamValid::VALID);
    this->component.loadParameters();
    ASSERT_TLM_TicksPerCommand_SIZE(1);
    ASSERT_TLM_TicksPerCommand(0, 3);
    this->invoke_to_run(0, 0);
    this->invoke_to_run(0, 0);
    ASSERT_from_cfsCommandOut_SIZE(0);
    this->invoke_to_run(0, 0);
    ASSERT_from_cfsCommandOut_SIZE(1);
    Fw::Buffer command = this->fromPortHistory_cfsCommandOut->at(0).data;
    this->invoke_to_cfsCommandReturnIn(0, command, this->fromPortHistory_cfsCommandOut->at(0).context);

    // Changed by command
    this->paramSet_TICKS_PER_COMMAND(2, Fw::ParamValid::VALID);
    this->paramSend_TICKS_PER_COMMAND(0, 1);
    ASSERT_CMD_RESPONSE_SIZE(1);
    ASSERT_CMD_RESPONSE(0, EchoCommander::OPCODE_TICKS_PER_COMMAND_SET, 1, Fw::CmdResponse::OK);
    ASSERT_TLM_TicksPerCommand_SIZE(2);
    ASSERT_TLM_TicksPerCommand(1, 2);
    this->invoke_to_run(0, 0);
    ASSERT_from_cfsCommandOut_SIZE(1);
    this->invoke_to_run(0, 0);
    ASSERT_from_cfsCommandOut_SIZE(2);

    // Saved to the parameter database
    this->paramSave_TICKS_PER_COMMAND(0, 2);
    ASSERT_CMD_RESPONSE_SIZE(2);
    ASSERT_CMD_RESPONSE(1, EchoCommander::OPCODE_TICKS_PER_COMMAND_SAVE, 2, Fw::CmdResponse::OK);

    // 0 is used as 1: a command every tick
    this->paramSet_TICKS_PER_COMMAND(0, Fw::ParamValid::VALID);
    this->paramSend_TICKS_PER_COMMAND(0, 3);
    ASSERT_TLM_TicksPerCommand(2, 1);
    command = this->fromPortHistory_cfsCommandOut->at(1).data;
    this->invoke_to_cfsCommandReturnIn(0, command, this->fromPortHistory_cfsCommandOut->at(1).context);
    this->invoke_to_run(0, 0);
    ASSERT_from_cfsCommandOut_SIZE(3);

    // The database holds no value: the default is used and reported
    EchoCommanderTester other;
    other.paramSet_TICKS_PER_COMMAND(0, Fw::ParamValid::INVALID);
    other.component.loadParameters();
    ASSERT_EQ(other.tlmHistory_TicksPerCommand->size(), 1U);
    ASSERT_EQ(other.tlmHistory_TicksPerCommand->at(0).arg, static_cast<U32>(ECHO_COMMANDER_TICKS_PER_COMMAND));
    (void)other.tickUntilCommand();
}

}  // namespace FPrimeApp

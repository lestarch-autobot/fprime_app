#include "OsalProbeTester.hpp"
#include <unistd.h>
#include <cstdlib>
#include "Os/FileSystem.hpp"

namespace FPrimeApp {

static const U32 CMD_SEQ = 7;

OsalProbeTester ::OsalProbeTester()
    : OsalProbeGTestBase("OsalProbeTester", OsalProbeTester::MAX_HISTORY_SIZE), component("OsalProbe") {
    this->initComponents();
    this->connectPorts();
    char scratch[] = "/tmp/OsalProbeUt.XXXXXX";
    const char* const created = ::mkdtemp(scratch);
    EXPECT_NE(created, nullptr);
    this->m_directory = scratch;
}

OsalProbeTester ::~OsalProbeTester() {
    Fw::String command;
    command.format("rm -rf %s", this->m_directory.toChar());
    (void)::system(command.toChar());
}

Fw::CmdStringArg OsalProbeTester ::path(const char* name) const {
    Fw::CmdStringArg result;
    result.format("%s/%s", this->m_directory.toChar(), name);
    return result;
}

void OsalProbeTester ::expectOk(FwOpcodeType opcode) {
    ASSERT_CMD_RESPONSE_SIZE(1);
    ASSERT_CMD_RESPONSE(0, opcode, CMD_SEQ, Fw::CmdResponse::OK);
    this->clearHistory();
}

void OsalProbeTester ::fsOp(OsalProbe_FsOp op,
                            const char* name,
                            const char* name2,
                            Os::FileSystemStatus status,
                            U64 value) {
    this->sendCmd_FS_OP(0, CMD_SEQ, op, this->path(name), this->path(name2));
    ASSERT_EVENTS_FsResult_SIZE(1);
    ASSERT_EVENTS_FsResult(0, op, status, value);
    this->expectOk(OsalProbe::OPCODE_FS_OP);
}

void OsalProbeTester ::testFile() {
    const Fw::CmdStringArg file = this->path("file");
    // Calls on a closed file report NOT_OPENED
    this->sendCmd_FILE_WRITE(0, CMD_SEQ, Fw::CmdStringArg("abc"));
    ASSERT_EVENTS_FileWritten(0, Os::FileStatus::NOT_OPENED, 0);
    this->expectOk(OsalProbe::OPCODE_FILE_WRITE);
    // Reading a missing file
    this->sendCmd_FILE_OPEN(0, CMD_SEQ, file, Os::FileMode::OPEN_READ, false);
    ASSERT_EVENTS_FileOpened(0, file.toChar(), Os::FileMode::OPEN_READ, Os::FileStatus::DOESNT_EXIST);
    this->expectOk(OsalProbe::OPCODE_FILE_OPEN);
    // Create, write, size
    this->sendCmd_FILE_OPEN(0, CMD_SEQ, file, Os::FileMode::OPEN_CREATE, false);
    ASSERT_EVENTS_FileOpened(0, file.toChar(), Os::FileMode::OPEN_CREATE, Os::FileStatus::OP_OK);
    this->expectOk(OsalProbe::OPCODE_FILE_OPEN);
    this->sendCmd_FILE_WRITE(0, CMD_SEQ, Fw::CmdStringArg("0123456789"));
    ASSERT_EVENTS_FileWritten(0, Os::FileStatus::OP_OK, 10);
    this->expectOk(OsalProbe::OPCODE_FILE_WRITE);
    this->sendCmd_FILE_SIZE(0, CMD_SEQ);
    ASSERT_EVENTS_FileSize(0, Os::FileStatus::OP_OK, 10, Os::FileStatus::OP_OK, 10);
    this->expectOk(OsalProbe::OPCODE_FILE_SIZE);
    this->sendCmd_FILE_CLOSE(0, CMD_SEQ);
    ASSERT_EVENTS_FileClosed_SIZE(1);
    this->expectOk(OsalProbe::OPCODE_FILE_CLOSE);
    // Read back with absolute and relative seeks
    this->sendCmd_FILE_OPEN(0, CMD_SEQ, file, Os::FileMode::OPEN_READ, false);
    ASSERT_EVENTS_FileOpened(0, file.toChar(), Os::FileMode::OPEN_READ, Os::FileStatus::OP_OK);
    this->expectOk(OsalProbe::OPCODE_FILE_OPEN);
    this->sendCmd_FILE_SEEK(0, CMD_SEQ, 4, true);
    ASSERT_EVENTS_FileSeek(0, Os::FileStatus::OP_OK, Os::FileStatus::OP_OK, 4);
    this->expectOk(OsalProbe::OPCODE_FILE_SEEK);
    this->sendCmd_FILE_SEEK(0, CMD_SEQ, -2, false);
    ASSERT_EVENTS_FileSeek(0, Os::FileStatus::OP_OK, Os::FileStatus::OP_OK, 2);
    this->expectOk(OsalProbe::OPCODE_FILE_SEEK);
    this->sendCmd_FILE_READ(0, CMD_SEQ, 3);
    ASSERT_EVENTS_FileRead(0, Os::FileStatus::OP_OK, 3, "234");
    this->expectOk(OsalProbe::OPCODE_FILE_READ);
    // A read past the end returns the bytes that remain
    this->sendCmd_FILE_READ(0, CMD_SEQ, OsalProbe::MAX_READ_SIZE);
    ASSERT_EVENTS_FileRead(0, Os::FileStatus::OP_OK, 5, "56789");
    this->expectOk(OsalProbe::OPCODE_FILE_READ);
    this->sendCmd_FILE_CLOSE(0, CMD_SEQ);
    this->expectOk(OsalProbe::OPCODE_FILE_CLOSE);
}

void OsalProbeTester ::testDirectory() {
    const Fw::CmdStringArg directory = this->path("dir");
    this->sendCmd_DIR_OPEN(0, CMD_SEQ, directory, Os::DirectoryOpenMode::READ);
    ASSERT_EVENTS_DirOpened(0, directory.toChar(), Os::DirectoryOpenMode::READ, Os::DirectoryStatus::DOESNT_EXIST);
    this->expectOk(OsalProbe::OPCODE_DIR_OPEN);
    this->sendCmd_DIR_OPEN(0, CMD_SEQ, directory, Os::DirectoryOpenMode::CREATE_EXCLUSIVE);
    ASSERT_EVENTS_DirOpened(0, directory.toChar(), Os::DirectoryOpenMode::CREATE_EXCLUSIVE, Os::DirectoryStatus::OP_OK);
    this->expectOk(OsalProbe::OPCODE_DIR_OPEN);
    ASSERT_EQ(Os::FileSystem::touch(this->path("dir/entry").toChar()), Os::FileSystem::Status::OP_OK);
    for (U32 pass = 0; pass < 2; pass++) {
        this->sendCmd_DIR_READ(0, CMD_SEQ);
        ASSERT_EVENTS_DirEntry(0, Os::DirectoryStatus::OP_OK, "entry");
        this->expectOk(OsalProbe::OPCODE_DIR_READ);
        this->sendCmd_DIR_READ(0, CMD_SEQ);
        ASSERT_EVENTS_DirEntry(0, Os::DirectoryStatus::NO_MORE_FILES, "");
        this->expectOk(OsalProbe::OPCODE_DIR_READ);
        this->sendCmd_DIR_REWIND(0, CMD_SEQ);
        ASSERT_EVENTS_DirRewound(0, Os::DirectoryStatus::OP_OK);
        this->expectOk(OsalProbe::OPCODE_DIR_REWIND);
    }
    this->sendCmd_DIR_CLOSE(0, CMD_SEQ);
    ASSERT_EVENTS_DirClosed_SIZE(1);
    this->expectOk(OsalProbe::OPCODE_DIR_CLOSE);
}

void OsalProbeTester ::testFileSystem() {
    typedef OsalProbe_FsOp Op;
    typedef Os::FileSystemStatus Status;
    this->fsOp(Op::CREATE_DIRECTORY, "d", "", Status::OP_OK, 0);
    this->fsOp(Op::CREATE_DIRECTORY, "d", "", Status::OP_OK, 0);
    this->fsOp(Op::CREATE_DIRECTORY_EXCLUSIVE, "d", "", Status::ALREADY_EXISTS, 0);
    this->fsOp(Op::GET_PATH_TYPE, "d", "", Status::OP_OK, static_cast<U64>(Os::FileSystem::PathType::DIRECTORY));
    this->fsOp(Op::TOUCH, "d/a", "", Status::OP_OK, 0);
    this->fsOp(Op::GET_PATH_TYPE, "d/a", "", Status::OP_OK, static_cast<U64>(Os::FileSystem::PathType::FILE));
    {
        Os::File file;
        ASSERT_EQ(file.open(this->path("d/a").toChar(), Os::File::OPEN_WRITE), Os::File::Status::OP_OK);
        FwSizeType size = 5;
        ASSERT_EQ(file.write(reinterpret_cast<const U8*>("12345"), size), Os::File::Status::OP_OK);
    }
    this->fsOp(Op::GET_FILE_SIZE, "d/a", "", Status::OP_OK, 5);
    this->fsOp(Op::COPY_FILE, "d/a", "d/b", Status::OP_OK, 0);
    this->fsOp(Op::APPEND_FILE, "d/a", "d/b", Status::OP_OK, 0);
    this->fsOp(Op::GET_FILE_SIZE, "d/b", "", Status::OP_OK, 10);
    this->fsOp(Op::RENAME, "d/b", "d/c", Status::OP_OK, 0);
    this->fsOp(Op::MOVE_FILE, "d/c", "e", Status::OP_OK, 0);
    this->fsOp(Op::GET_FILE_SIZE, "e", "", Status::OP_OK, 10);
    this->fsOp(Op::REMOVE_FILE, "e", "", Status::OP_OK, 0);
    this->fsOp(Op::REMOVE_FILE, "e", "", Status::DOESNT_EXIST, 0);
    this->fsOp(Op::REMOVE_FILE, "d/a", "", Status::OP_OK, 0);
    this->fsOp(Op::REMOVE_DIRECTORY, "d", "", Status::OP_OK, 0);
    // The free space is not predictable: check the status only
    this->sendCmd_FS_OP(0, CMD_SEQ, Op::GET_FREE_SPACE, this->path(""), Fw::CmdStringArg(""));
    ASSERT_EVENTS_FsResult_SIZE(1);
    ASSERT_EQ(this->eventHistory_FsResult->at(0).status, Status::OP_OK);
    this->expectOk(OsalProbe::OPCODE_FS_OP);
}

void OsalProbeTester ::testOsalObjects() {
    this->sendCmd_REPORT_OSAL_OBJECTS(0, CMD_SEQ);
    ASSERT_EVENTS_OsalObjects_SIZE(1);
    // The values of the stub, test/ut/OsalObjectCounterStub.cpp
    ASSERT_EVENTS_OsalObjects(0, OsalProbe_OsalObjectCounts(1, 2, 3, 4, 5, 6, 7, 8, 9, 10));
    this->expectOk(OsalProbe::OPCODE_REPORT_OSAL_OBJECTS);
}

void OsalProbeTester ::testValidation() {
    const Fw::CmdStringArg file = this->path("file");
    this->sendCmd_FILE_OPEN(0, CMD_SEQ, file, Os::FileMode::OPEN_NO_MODE, false);
    ASSERT_CMD_RESPONSE(0, OsalProbe::OPCODE_FILE_OPEN, CMD_SEQ, Fw::CmdResponse::VALIDATION_ERROR);
    this->clearHistory();
    this->sendCmd_FILE_READ(0, CMD_SEQ, OsalProbe::MAX_READ_SIZE + 1);
    ASSERT_CMD_RESPONSE(0, OsalProbe::OPCODE_FILE_READ, CMD_SEQ, Fw::CmdResponse::VALIDATION_ERROR);
    this->clearHistory();
    this->sendCmd_FILE_SEEK(0, CMD_SEQ, -1, true);
    ASSERT_CMD_RESPONSE(0, OsalProbe::OPCODE_FILE_SEEK, CMD_SEQ, Fw::CmdResponse::VALIDATION_ERROR);
    this->clearHistory();
    // A second open of the open file or directory
    this->sendCmd_FILE_OPEN(0, CMD_SEQ, file, Os::FileMode::OPEN_CREATE, true);
    this->expectOk(OsalProbe::OPCODE_FILE_OPEN);
    this->sendCmd_FILE_OPEN(0, CMD_SEQ, file, Os::FileMode::OPEN_CREATE, true);
    ASSERT_CMD_RESPONSE(0, OsalProbe::OPCODE_FILE_OPEN, CMD_SEQ, Fw::CmdResponse::VALIDATION_ERROR);
    this->clearHistory();
    this->sendCmd_DIR_OPEN(0, CMD_SEQ, this->path(""), Os::DirectoryOpenMode::READ);
    this->expectOk(OsalProbe::OPCODE_DIR_OPEN);
    this->sendCmd_DIR_OPEN(0, CMD_SEQ, this->path(""), Os::DirectoryOpenMode::READ);
    ASSERT_CMD_RESPONSE(0, OsalProbe::OPCODE_DIR_OPEN, CMD_SEQ, Fw::CmdResponse::VALIDATION_ERROR);
    this->clearHistory();
    ASSERT_EVENTS_SIZE(0);
}

}  // namespace FPrimeApp

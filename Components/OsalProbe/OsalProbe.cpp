// ======================================================================
// \title  OsalProbe.cpp
// \brief  Test support: runs single Os file, directory and file system calls on command
// ======================================================================
#include "Components/OsalProbe/OsalProbe.hpp"
#include "Fw/Types/Assert.hpp"
#include "Fw/Types/String.hpp"
#include "Os/FileSystem.hpp"

namespace FPrimeApp {

//! Largest value reported in a U32 event argument
static U32 saturate(FwSizeType value) {
    return (value > 0xFFFFFFFFU) ? 0xFFFFFFFFU : static_cast<U32>(value);
}

static Os::FileStatus fileStatus(Os::File::Status status) {
    return static_cast<Os::FileStatus::T>(status);
}

static Os::DirectoryStatus directoryStatus(Os::Directory::Status status) {
    return static_cast<Os::DirectoryStatus::T>(status);
}

OsalProbe ::OsalProbe(const char* const compName) : OsalProbeComponentBase(compName) {}

OsalProbe ::~OsalProbe() {}

void OsalProbe ::FILE_OPEN_cmdHandler(FwOpcodeType opCode,
                                      U32 cmdSeq,
                                      const Fw::CmdStringArg& path,
                                      const Os::FileMode& mode,
                                      bool overwrite) {
    // Os::File asserts on a mode outside this range and on an open of an open file
    if ((not mode.isValid()) || (mode == Os::FileMode::OPEN_NO_MODE) || this->m_file.isOpen()) {
        this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::VALIDATION_ERROR);
        return;
    }
    const Os::File::Status status =
        this->m_file.open(path.toChar(), static_cast<Os::File::Mode>(mode.e),
                          overwrite ? Os::File::OverwriteType::OVERWRITE : Os::File::OverwriteType::NO_OVERWRITE);
    this->log_ACTIVITY_HI_FileOpened(path, mode, fileStatus(status));
    this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::OK);
}

void OsalProbe ::FILE_CLOSE_cmdHandler(FwOpcodeType opCode, U32 cmdSeq) {
    this->m_file.close();
    this->log_ACTIVITY_HI_FileClosed();
    this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::OK);
}

void OsalProbe ::FILE_WRITE_cmdHandler(FwOpcodeType opCode, U32 cmdSeq, const Fw::CmdStringArg& data) {
    FwSizeType size = data.length();
    const Os::File::Status status = this->m_file.write(reinterpret_cast<const U8*>(data.toChar()), size);
    this->log_ACTIVITY_HI_FileWritten(fileStatus(status), saturate(size));
    this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::OK);
}

void OsalProbe ::FILE_READ_cmdHandler(FwOpcodeType opCode, U32 cmdSeq, U32 size) {
    if (size > MAX_READ_SIZE) {
        this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::VALIDATION_ERROR);
        return;
    }
    U8 buffer[MAX_READ_SIZE + 1];
    FwSizeType read_size = size;
    const Os::File::Status status = this->m_file.read(buffer, read_size);
    FW_ASSERT(read_size <= MAX_READ_SIZE, static_cast<FwAssertArgType>(read_size));
    buffer[(status == Os::File::Status::OP_OK) ? read_size : 0] = 0;
    const Fw::LogStringArg text(reinterpret_cast<const char*>(buffer));
    this->log_ACTIVITY_HI_FileRead(fileStatus(status), saturate(read_size), text);
    this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::OK);
}

void OsalProbe ::FILE_SEEK_cmdHandler(FwOpcodeType opCode, U32 cmdSeq, I32 offset, bool absolute) {
    // Os::File asserts on a negative absolute offset
    if (absolute && (offset < 0)) {
        this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::VALIDATION_ERROR);
        return;
    }
    const Os::File::Status status =
        this->m_file.seek(offset, absolute ? Os::File::SeekType::ABSOLUTE : Os::File::SeekType::RELATIVE);
    FwSizeType position = 0;
    const Os::File::Status position_status = this->m_file.position(position);
    this->log_ACTIVITY_HI_FileSeek(fileStatus(status), fileStatus(position_status), saturate(position));
    this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::OK);
}

void OsalProbe ::FILE_SIZE_cmdHandler(FwOpcodeType opCode, U32 cmdSeq) {
    FwSizeType size = 0;
    const Os::File::Status status = this->m_file.size(size);
    FwSizeType position = 0;
    const Os::File::Status position_status = this->m_file.position(position);
    this->log_ACTIVITY_HI_FileSize(fileStatus(status), saturate(size), fileStatus(position_status), saturate(position));
    this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::OK);
}

void OsalProbe ::DIR_OPEN_cmdHandler(FwOpcodeType opCode,
                                     U32 cmdSeq,
                                     const Fw::CmdStringArg& path,
                                     const Os::DirectoryOpenMode& mode) {
    if ((not mode.isValid()) || this->m_directory.isOpen()) {
        this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::VALIDATION_ERROR);
        return;
    }
    const Os::Directory::Status status =
        this->m_directory.open(path.toChar(), static_cast<Os::Directory::OpenMode>(mode.e));
    this->log_ACTIVITY_HI_DirOpened(path, mode, directoryStatus(status));
    this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::OK);
}

void OsalProbe ::DIR_READ_cmdHandler(FwOpcodeType opCode, U32 cmdSeq) {
    Fw::LogStringArg name;
    const Os::Directory::Status status = this->m_directory.read(name);
    if (status != Os::Directory::Status::OP_OK) {
        name = "";
    }
    this->log_ACTIVITY_HI_DirEntry(directoryStatus(status), name);
    this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::OK);
}

void OsalProbe ::DIR_REWIND_cmdHandler(FwOpcodeType opCode, U32 cmdSeq) {
    this->log_ACTIVITY_HI_DirRewound(directoryStatus(this->m_directory.rewind()));
    this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::OK);
}

void OsalProbe ::DIR_CLOSE_cmdHandler(FwOpcodeType opCode, U32 cmdSeq) {
    this->m_directory.close();
    this->log_ACTIVITY_HI_DirClosed();
    this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::OK);
}

void OsalProbe ::FS_OP_cmdHandler(FwOpcodeType opCode,
                                  U32 cmdSeq,
                                  const OsalProbe_FsOp& op,
                                  const Fw::CmdStringArg& path,
                                  const Fw::CmdStringArg& path2) {
    Os::FileSystem::Status status = Os::FileSystem::Status::OTHER_ERROR;
    U64 value = 0;
    FwSizeType size = 0;
    FwSizeType total = 0;
    Os::FileSystem::PathType path_type = Os::FileSystem::PathType::NOT_EXIST;
    switch (op.e) {
        case OsalProbe_FsOp::CREATE_DIRECTORY:
            status = Os::FileSystem::createDirectory(path.toChar(), false);
            break;
        case OsalProbe_FsOp::CREATE_DIRECTORY_EXCLUSIVE:
            status = Os::FileSystem::createDirectory(path.toChar(), true);
            break;
        case OsalProbe_FsOp::REMOVE_DIRECTORY:
            status = Os::FileSystem::removeDirectory(path.toChar());
            break;
        case OsalProbe_FsOp::TOUCH:
            status = Os::FileSystem::touch(path.toChar());
            break;
        case OsalProbe_FsOp::REMOVE_FILE:
            status = Os::FileSystem::removeFile(path.toChar());
            break;
        case OsalProbe_FsOp::RENAME:
            status = Os::FileSystem::rename(path.toChar(), path2.toChar());
            break;
        case OsalProbe_FsOp::MOVE_FILE:
            status = Os::FileSystem::moveFile(path.toChar(), path2.toChar());
            break;
        case OsalProbe_FsOp::COPY_FILE:
            status = Os::FileSystem::copyFile(path.toChar(), path2.toChar());
            break;
        case OsalProbe_FsOp::APPEND_FILE:
            status = Os::FileSystem::appendFile(path.toChar(), path2.toChar(), true);
            break;
        case OsalProbe_FsOp::GET_FILE_SIZE:
            status = Os::FileSystem::getFileSize(path.toChar(), size);
            value = static_cast<U64>(size);
            break;
        case OsalProbe_FsOp::GET_PATH_TYPE:
            status = Os::FileSystem::getSingleton()._getPathType(path.toChar(), path_type);
            value = static_cast<U64>(path_type);
            break;
        case OsalProbe_FsOp::GET_FREE_SPACE:
            status = Os::FileSystem::getFreeSpace(path.toChar(), total, size);
            value = static_cast<U64>(size);
            break;
        default:
            this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::VALIDATION_ERROR);
            return;
    }
    this->log_ACTIVITY_HI_FsResult(op, static_cast<Os::FileSystemStatus::T>(status), value);
    this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::OK);
}

void OsalProbe ::REPORT_OSAL_OBJECTS_cmdHandler(FwOpcodeType opCode, U32 cmdSeq) {
    OsalProbe_OsalObjectCounts counts;
    countOsalObjects(counts);
    this->log_ACTIVITY_HI_OsalObjects(counts);
    this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::OK);
}

}  // namespace FPrimeApp

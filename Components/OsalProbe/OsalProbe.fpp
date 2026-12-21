module FPrimeApp {

    @ Test support: runs single Os::File, Os::Directory and Os::FileSystem calls
    @ on command and reports each returned status in an event, and reports the
    @ number of OSAL objects in use. It lets a test exercise the Os services
    @ selected for the deployment against the running system. Not for flight
    @ topologies.
    passive component OsalProbe {

        @ Os::FileSystem operation run by FS_OP
        enum FsOp : U8 {
            CREATE_DIRECTORY           @< createDirectory(path)
            CREATE_DIRECTORY_EXCLUSIVE @< createDirectory(path, errorIfAlreadyExists)
            REMOVE_DIRECTORY           @< removeDirectory(path)
            TOUCH                      @< touch(path)
            REMOVE_FILE                @< removeFile(path)
            RENAME                     @< rename(path, path2)
            MOVE_FILE                  @< moveFile(path, path2)
            COPY_FILE                  @< copyFile(path, path2)
            APPEND_FILE                @< appendFile(path, path2, createMissingDest)
            GET_FILE_SIZE              @< getFileSize(path); value is the size
            GET_PATH_TYPE              @< _getPathType(path); value is the Os::FileSystem::PathType
            GET_FREE_SPACE             @< getFreeSpace(path); value is the free byte count
        }

        @ Number of OSAL objects in use, per object type
        struct OsalObjectCounts {
            tasks: U32
            queues: U32
            binarySemaphores: U32
            countingSemaphores: U32
            mutexes: U32
            conditionVariables: U32
            streams: U32
            directories: U32
            timeBases: U32
            modules: U32
        }

        # ----------------------------------------------------------------------
        # Os::File: the commands act on the one file of the component
        # ----------------------------------------------------------------------

        @ Open the file
        sync command FILE_OPEN(
            path: string size FW_CMD_STRING_MAX_SIZE @< Path of the file
            mode: Os.FileMode @< Open mode
            overwrite: bool @< With OPEN_CREATE: replace an existing file
        )

        @ Close the file
        sync command FILE_CLOSE()

        @ Write text at the position of the file
        sync command FILE_WRITE(
            data: string size FW_CMD_STRING_MAX_SIZE @< Bytes to write, without a terminator
        )

        @ Read from the position of the file
        sync command FILE_READ(
            byteCount: U32 @< Bytes to read, at most 64
        )

        @ Move the position of the file
        sync command FILE_SEEK(
            offset: I32 @< Offset in bytes
            absolute: bool @< From the start of the file; otherwise from the position
        )

        @ Report the size and the position of the file
        sync command FILE_SIZE()

        # ----------------------------------------------------------------------
        # Os::Directory: the commands act on the one directory of the component
        # ----------------------------------------------------------------------

        @ Open the directory
        sync command DIR_OPEN(
            path: string size FW_CMD_STRING_MAX_SIZE @< Path of the directory
            mode: Os.DirectoryOpenMode @< Open mode
        )

        @ Read the next entry of the directory
        sync command DIR_READ()

        @ Return to the first entry of the directory
        sync command DIR_REWIND()

        @ Close the directory
        sync command DIR_CLOSE()

        # ----------------------------------------------------------------------
        # Os::FileSystem
        # ----------------------------------------------------------------------

        @ Run one Os::FileSystem operation
        sync command FS_OP(
            op: FsOp @< Operation
            path: string size FW_CMD_STRING_MAX_SIZE @< Path, or source path
            path2: string size FW_CMD_STRING_MAX_SIZE @< Destination path; ignored by operations on one path
        )

        # ----------------------------------------------------------------------
        # OSAL objects
        # ----------------------------------------------------------------------

        @ Report the number of OSAL objects in use
        sync command REPORT_OSAL_OBJECTS()

        # ----------------------------------------------------------------------
        # Events
        # ----------------------------------------------------------------------

        event FileOpened(path: string size FW_CMD_STRING_MAX_SIZE, mode: Os.FileMode, status: Os.FileStatus) \
            severity activity high \
            format "File open {} mode {}: {}"

        event FileClosed() \
            severity activity high \
            format "File closed"

        event FileWritten(status: Os.FileStatus, byteCount: U32) \
            severity activity high \
            format "File write: {}, {} bytes"

        event FileRead(status: Os.FileStatus, byteCount: U32, data: string size 64) \
            severity activity high \
            format "File read: {}, {} bytes: {}"

        event FileSeek(status: Os.FileStatus, positionStatus: Os.FileStatus, position: U32) \
            severity activity high \
            format "File seek: {}; position {}: {}"

        event FileSize(status: Os.FileStatus, byteCount: U32, positionStatus: Os.FileStatus, position: U32) \
            severity activity high \
            format "File size {}: {}; position {}: {}"

        event DirOpened(path: string size FW_CMD_STRING_MAX_SIZE, mode: Os.DirectoryOpenMode, status: Os.DirectoryStatus) \
            severity activity high \
            format "Directory open {} mode {}: {}"

        event DirEntry(status: Os.DirectoryStatus, name: string size 64) \
            severity activity high \
            format "Directory read: {}: {}"

        event DirRewound(status: Os.DirectoryStatus) \
            severity activity high \
            format "Directory rewind: {}"

        event DirClosed() \
            severity activity high \
            format "Directory closed"

        event FsResult(op: FsOp, status: Os.FileSystemStatus, value: U64) \
            severity activity high \
            format "File system {}: {}, value {}"

        event OsalObjects(counts: OsalObjectCounts) \
            severity activity high \
            format "OSAL objects in use: {}"

        ###############################################################################
        # Standard AC Ports
        ###############################################################################
        time get port timeCaller
        command reg port cmdRegOut
        command recv port cmdIn
        command resp port cmdResponseOut
        event port logOut
        text event port logTextOut
    }
}

# FPrimeApp::OsalProbe

A passive component that runs single `Os::File`, `Os::Directory` and `Os::FileSystem` calls on command and
reports each returned status in an event, and that reports the number of OSAL objects in use. It is test
support for the reference deployment: it lets an integration test exercise the Os services selected for the
deployment (the OSAL implementations of `fprime_cfs`) on the real OSAL and the real `/cf` and `/ram` volumes
of the running cFS system, where the stock `Svc.FileManager` reaches only part of the interface, and lets a
test compare the OSAL object counts before and after a restart of the application.

Do not instantiate the component in a flight topology: its commands read, write and remove any path.
Nothing but this sentence and the topology of the deployment keeps it out of a build.

## Commands

All commands are sync and respond `OK` once the call was made, whatever status the call returned: the
status is the result, reported in the event.

| Name | Call | Event |
| --- | --- | --- |
| `FILE_OPEN(path, mode, overwrite)` | `Os::File::open` on the one file of the component | `FileOpened` |
| `FILE_CLOSE` | `Os::File::close` | `FileClosed` |
| `FILE_WRITE(data)` | `Os::File::write` of the text, without terminator | `FileWritten` |
| `FILE_READ(byteCount)` | `Os::File::read` of at most 64 bytes | `FileRead` |
| `FILE_SEEK(offset, absolute)` | `Os::File::seek`, then `position` | `FileSeek` |
| `FILE_SIZE` | `Os::File::size` and `position` | `FileSize` |
| `DIR_OPEN(path, mode)` | `Os::Directory::open` on the one directory of the component | `DirOpened` |
| `DIR_READ` | `Os::Directory::read` | `DirEntry` |
| `DIR_REWIND` | `Os::Directory::rewind` | `DirRewound` |
| `DIR_CLOSE` | `Os::Directory::close` | `DirClosed` |
| `FS_OP(op, path, path2)` | The `Os::FileSystem` call named by `op` (`FsOp`) | `FsResult`, with the size, path type or free bytes as value |
| `REPORT_OSAL_OBJECTS` | `OS_ForEachObjectOfType` per object type | `OsalObjects` |

A command whose Os call would assert responds `VALIDATION_ERROR` without making the call: an open of the
file or the directory while it is open, a mode outside the enumeration or `OPEN_NO_MODE`, a read of more
than 64 bytes, a negative absolute seek offset, an `FsOp` outside the enumeration. Data read is reported
as text up to its first zero byte.

## Use

`test/int/test_osal_file_services.py` of `fprime_cfs_reference` runs the scenario file
`FPrimeCfs/Os/Cfs/test/osal-file-scenario.txt` of `fprime_cfs` through these commands and compares each
result with the recorded one. The unit test `CfsFileScenarioTests.cpp` of `fprime_cfs` runs the same file on
the OSAL fake, so the fake and the POSIX OSAL are held to the same results. `test/int/test_es_restart.py`
uses `REPORT_OSAL_OBJECTS`.

## Requirements

| Requirement | Description | Verification |
| --- | --- | --- |
| FPRIMEAPP-OSALPROBE-001 | Each file, directory and file system command shall make the one Os call it names and report the returned status, and the value where the call returns one, in its event. | Unit Test, Integration Test |
| FPRIMEAPP-OSALPROBE-002 | `REPORT_OSAL_OBJECTS` shall report the number of OSAL objects in use per object type. | Unit Test (counter stubbed), Integration Test |

## Unit tests

`test/ut`, on the autocoded `OsalProbeGTestBase`, with the Os services the unit-test build selects and a
stub of the OSAL object counter. Run by hand (`fprime-util check`); no workflow runs them.

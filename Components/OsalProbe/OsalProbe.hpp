// ======================================================================
// \title  OsalProbe.hpp
// \brief  Test support: runs single Os file, directory and file system calls on command
// ======================================================================
#ifndef FPrimeApp_OsalProbe_HPP
#define FPrimeApp_OsalProbe_HPP

#include "Components/OsalProbe/OsalProbeComponentAc.hpp"
#include "Os/Directory.hpp"
#include "Os/File.hpp"

namespace FPrimeApp {

//! \brief count the OSAL objects in use
//!
//! Implemented on OSAL in the cFS build (OsalObjectCounter.cpp) and by a stub in the unit test build.
void countOsalObjects(OsalProbe_OsalObjectCounts& counts);

class OsalProbe final : public OsalProbeComponentBase {
  public:
    //! Largest FILE_READ size: the capacity of the FileRead event text
    static constexpr U32 MAX_READ_SIZE = 64;

    //! Construct OsalProbe object
    OsalProbe(const char* const compName  //!< The component name
    );

    //! Destroy OsalProbe object
    ~OsalProbe();

  private:
    // ----------------------------------------------------------------------
    // Command handlers: each runs one Os call, reports its status in an event
    // and responds OK. VALIDATION_ERROR answers an argument outside its range.
    // ----------------------------------------------------------------------

    void FILE_OPEN_cmdHandler(FwOpcodeType opCode,
                              U32 cmdSeq,
                              const Fw::CmdStringArg& path,
                              const Os::FileMode& mode,
                              bool overwrite) override;
    void FILE_CLOSE_cmdHandler(FwOpcodeType opCode, U32 cmdSeq) override;
    void FILE_WRITE_cmdHandler(FwOpcodeType opCode, U32 cmdSeq, const Fw::CmdStringArg& data) override;
    void FILE_READ_cmdHandler(FwOpcodeType opCode, U32 cmdSeq, U32 size) override;
    void FILE_SEEK_cmdHandler(FwOpcodeType opCode, U32 cmdSeq, I32 offset, bool absolute) override;
    void FILE_SIZE_cmdHandler(FwOpcodeType opCode, U32 cmdSeq) override;
    void DIR_OPEN_cmdHandler(FwOpcodeType opCode,
                             U32 cmdSeq,
                             const Fw::CmdStringArg& path,
                             const Os::DirectoryOpenMode& mode) override;
    void DIR_READ_cmdHandler(FwOpcodeType opCode, U32 cmdSeq) override;
    void DIR_REWIND_cmdHandler(FwOpcodeType opCode, U32 cmdSeq) override;
    void DIR_CLOSE_cmdHandler(FwOpcodeType opCode, U32 cmdSeq) override;
    void FS_OP_cmdHandler(FwOpcodeType opCode,
                          U32 cmdSeq,
                          const OsalProbe_FsOp& op,
                          const Fw::CmdStringArg& path,
                          const Fw::CmdStringArg& path2) override;
    void REPORT_OSAL_OBJECTS_cmdHandler(FwOpcodeType opCode, U32 cmdSeq) override;

    Os::File m_file;            //!< The file the FILE_ commands act on
    Os::Directory m_directory;  //!< The directory the DIR_ commands act on
};

}  // namespace FPrimeApp

#endif

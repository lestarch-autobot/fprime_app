#ifndef FPrimeApp_OsalProbeTester_HPP
#define FPrimeApp_OsalProbeTester_HPP

#include "Components/OsalProbe/OsalProbe.hpp"
#include "OsalProbeGTestBase.hpp"

namespace FPrimeApp {

class OsalProbeTester final : public OsalProbeGTestBase {
  public:
    static const U32 MAX_HISTORY_SIZE = 10;
    static const FwEnumStoreType TEST_INSTANCE_ID = 0;

    OsalProbeTester();
    ~OsalProbeTester();

    //! FILE_ commands run the Os::File calls and report each status
    void testFile();
    //! DIR_ commands run the Os::Directory calls and report each status
    void testDirectory();
    //! FS_OP runs each Os::FileSystem operation and reports its status and value
    void testFileSystem();
    //! REPORT_OSAL_OBJECTS reports the counts of the object counter
    void testOsalObjects();
    //! Arguments that Os would assert on are refused with VALIDATION_ERROR
    void testValidation();

  private:
    void connectPorts();    //!< Connects all ports for the component under test (auto-generated)
    void initComponents();  //!< Initializes the component under test (auto-generated)

    //! Path of an entry of the scratch directory of the test
    Fw::CmdStringArg path(const char* name) const;
    //! Expect one OK response to the opcode, then clear the history
    void expectOk(FwOpcodeType opcode);
    //! Expect one VALIDATION_ERROR response and no event; clear the history
    void expectRefused(FwOpcodeType opCode);
    //! Run FS_OP and expect the status and the value
    void fsOp(OsalProbe_FsOp op, const char* name, const char* name2, Os::FileSystemStatus status, U64 value);

    OsalProbe component;
    Fw::String m_directory;  //!< Scratch directory of the test
};

}  // namespace FPrimeApp

#endif

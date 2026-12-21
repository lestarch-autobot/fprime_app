#ifndef FPrimeApp_FatalTriggerTester_HPP
#define FPrimeApp_FatalTriggerTester_HPP

#include "Components/FatalTrigger/FatalTrigger.hpp"
#include "FatalTriggerGTestBase.hpp"

namespace FPrimeApp {

class FatalTriggerTester final : public FatalTriggerGTestBase {
  public:
    static const U32 MAX_HISTORY_SIZE = 10;
    static const FwEnumStoreType TEST_INSTANCE_ID = 0;

    FatalTriggerTester();
    ~FatalTriggerTester();

    //! TRIGGER_FATAL raises FatalTriggered once and responds OK
    void testTriggerFatal();

    //! TRIGGER_ASSERT fails one assertion carrying the commanded value
    void testTriggerAssert();

  private:
    void connectPorts();    //!< Connects all ports for the component under test (auto-generated)
    void initComponents();  //!< Initializes the component under test (auto-generated)

    FatalTrigger component;
};

}  // namespace FPrimeApp

#endif

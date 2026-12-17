#ifndef FPrimeApp_FatalTrigger_HPP
#define FPrimeApp_FatalTrigger_HPP

#include "Components/FatalTrigger/FatalTriggerComponentAc.hpp"

namespace FPrimeApp {

class FatalTrigger final : public FatalTriggerComponentBase {
  public:
    //! Construct FatalTrigger object
    explicit FatalTrigger(const char* const compName  //!< The component name
    );

    //! Destroy FatalTrigger object
    ~FatalTrigger();

  private:
    //! Handler implementation for command TRIGGER_FATAL
    //!
    //! Raises FatalTriggered, then responds OK. The response is sent only if
    //! the FATAL handler of the deployment returns.
    void TRIGGER_FATAL_cmdHandler(FwOpcodeType opCode,  //!< The opcode
                                  U32 cmdSeq            //!< The command sequence number
                                  ) override;
};

}  // namespace FPrimeApp

#endif

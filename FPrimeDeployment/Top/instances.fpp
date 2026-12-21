module FPrimeApp {

  # ----------------------------------------------------------------------
  # Base ID Convention
  # ----------------------------------------------------------------------
  #
  # All Base IDs follow the 8-digit hex format: 0xDSSCCxxx
  #
  # Where:
  #   D   = Deployment digit (1 for this deployment)
  #   SS  = Subtopology digits (00 for main topology, 01-05 for subtopologies)
  #   CC  = Component digits (00, 01, 02, etc.)
  #   xxx = Reserved for internal component items (events, commands, telemetry)
  #
  # The CfsCore and ComCfs subtopologies use their own base IDs defined in
  # CfsCoreConfig and ComCfsConfig respectively.

  # ----------------------------------------------------------------------
  # Defaults
  # ----------------------------------------------------------------------

  module Default {
    constant QUEUE_SIZE = 10
    constant STACK_SIZE = 64 * 1024
  }

  # ----------------------------------------------------------------------
  # Active component instances
  # ----------------------------------------------------------------------

  instance rateGroup1: Svc.ActiveRateGroup base id 0x10001000 \
    queue size Default.QUEUE_SIZE \
    stack size Default.STACK_SIZE \
    priority 120  # cFS/OSAL semantics: lower = more urgent; most urgent app task

  @ Parameter database stored in a cFE Table Services critical table
  instance tblPrmDb: FPrimeCfs.TblPrmDb base id 0x1003B000 \
    queue size Default.QUEUE_SIZE \
    stack size Default.STACK_SIZE \
    priority 180

  @ File management by ground command, on the OSAL file system
  instance fileManager: Svc.FileManager base id 0x1003C000 \
    queue size Default.QUEUE_SIZE \
    stack size Default.STACK_SIZE \
    priority 190

  # ----------------------------------------------------------------------
  # Passive component instances
  # ----------------------------------------------------------------------

  instance rateGroupDriver: Svc.RateGroupDriver base id 0x10011000

  instance echoResponder: FPrimeApp.EchoResponder base id 0x10020000

  instance echoCommander: FPrimeApp.EchoCommander base id 0x10021000

  instance fatalTrigger: FPrimeApp.FatalTrigger base id 0x10022000

  instance osalProbe: FPrimeApp.OsalProbe base id 0x10023000

}

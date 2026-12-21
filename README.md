# F Prime CFS Reference App

This is a reference cFS app constructed using the F Prime framework.

See [fprime_cfs](https://github.com/fprime-community/fprime_cfs) for more information on how to build cFS applications using the F Prime framework.

## Components

| Component | Purpose | SDD |
| --- | --- | --- |
| `FPrimeApp::EchoResponder` | Echoes raw cFS command payloads from the native `raw_commander` app back as raw cFS telemetry | [SDD](./Components/EchoResponder/docs/sdd.md) |
| `FPrimeApp::EchoCommander` | Sends raw cFS commands to the native `raw_commanded` app every `TICKS_PER_COMMAND` rate-group ticks (a parameter, default 10) and checks the telemetry echo | [SDD](./Components/EchoCommander/docs/sdd.md) |
| `FPrimeApp::FatalTrigger` | Test support: raises a FATAL event or fails an assertion on command, to exercise the FATAL and assertion handling of the deployment | [SDD](./Components/FatalTrigger/docs/sdd.md) |
| `FPrimeApp::OsalProbe` | Test support: runs single `Os::File`, `Os::Directory` and `Os::FileSystem` calls on command and reports the OSAL object counts | [SDD](./Components/OsalProbe/docs/sdd.md) |

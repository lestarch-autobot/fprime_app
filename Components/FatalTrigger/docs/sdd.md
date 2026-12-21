# FPrimeApp::FatalTrigger

A passive component that raises a FATAL event or fails an assertion on command. It is test support for the
reference deployment: it exists so that an operator or an integration test can exercise the FATAL handling
(`FPrimeCfs::CfsFatalHandler` in the `CfsCore` subtopology) and the assertion handling (`FPrimeCfs::CfsSysLog`
and `Svc::AssertFatalAdapter`) of the deployment: the hosting cFS application stops, cFS and the other
applications keep running.

## Commands

| Name | Kind | Description |
| --- | --- | --- |
| `TRIGGER_FATAL` | sync | Raises `FatalTriggered`, then responds `OK` |
| `TRIGGER_ASSERT` | sync | Fails `FW_ASSERT(0, value)` with the `value` argument (`U32`) of the command; responds `EXECUTION_ERROR` if the assertion returns |

## Events

| Name | Severity | Description |
| --- | --- | --- |
| `FatalTriggered` | FATAL | A FATAL was commanded |

## Behavior

`TRIGGER_FATAL` emits `FatalTriggered` on the task that dispatches the command (the `CfsCore.cmdDisp` task,
a child task of the F Prime cFS application). `Svc::EventManager` announces the FATAL to the FATAL handler
on that same task. With `FPrimeCfs::CfsFatalHandler` the handler does not return, so the `OK` command
response is never sent and the command stays open on the ground.

`TRIGGER_ASSERT` fails one `FW_ASSERT` on that same task, with the commanded value as the assertion argument,
so that a test can recognise its own assertion in the assertion text. In the reference deployment the
assertion hook of `FPrimeCfs::CfsSysLog` writes the text to the cFE ES system log, `Svc::AssertFatalAdapter`
raises its `AF_ASSERT_1` FATAL event, and the FATAL handler then acts as for `TRIGGER_FATAL`. The handler
returns only when the assertion hook returns or assertions are compiled out (`FW_ASSERT_LEVEL` of
`FW_NO_ASSERT`); the command then responds `EXECUTION_ERROR`, as it did not do what was commanded.

After either command, cFE ES deletes the F Prime application and its application record. The cFE ES
command `CFE_ES_START_APP_CC` starts it again; `CFE_ES_RESTART_APP_CC` is rejected, as ES no longer knows
an application of that name.

The commands have no arming step, by design. Do not instantiate the component in a flight topology.
Nothing but this sentence and the topology of the deployment keeps the component out of a build: it is
compiled with the other components of `fprime_app` and instantiated in `FPrimeDeployment`.

The assertion argument is an `FwAssertArgType`, a signed 32-bit integer on the reference platform: a
commanded value above `0x7FFFFFFF` is reported as a negative number.

`fprime_app` has no project of its own: the unit test of the component is built by an F Prime unit-test
project that adds this directory, and no workflow runs it.

## Requirements

| Requirement | Description | Verification |
| --- | --- | --- |
| FPRIMEAPP-FATALTRIGGER-001 | On `TRIGGER_FATAL` the component shall raise the `FatalTriggered` FATAL event once. | Unit Test |
| FPRIMEAPP-FATALTRIGGER-002 | On `TRIGGER_ASSERT` the component shall fail one `FW_ASSERT` whose argument is the commanded value. | Unit Test |

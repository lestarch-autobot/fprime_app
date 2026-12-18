# FPrimeApp::FatalTrigger

A passive component that raises a FATAL event on command. It is test support for the reference
deployment: it exists so that an operator or an integration test can exercise the FATAL handling of the deployment (`FPrimeCfs::CfsFatalHandler` in the `CfsCore`
subtopology): the hosting cFS application stops, cFS and the other applications keep running.

## Commands

| Name | Kind | Description |
| --- | --- | --- |
| `TRIGGER_FATAL` | sync | Raises `FatalTriggered`, then responds `OK` |

## Events

| Name | Severity | Description |
| --- | --- | --- |
| `FatalTriggered` | FATAL | A FATAL was commanded |

## Behavior

`TRIGGER_FATAL` emits `FatalTriggered` on the task that dispatches the command (the `CfsCore.cmdDisp` task,
a child task of the F Prime cFS application). `Svc::EventManager` announces the FATAL to the FATAL handler
on that same task. With `FPrimeCfs::CfsFatalHandler` the handler does not return, so the `OK` command
response is never sent and the command stays open on the ground.

After the command, cFE ES deletes the F Prime application. Restart cFS to bring it back.

The command has no arming step, by design. Do not instantiate the component in a flight topology.

The unit test of the component is run by hand (`fprime-util check`); no workflow runs it.

## Requirements

| Requirement | Description | Verification |
| --- | --- | --- |
| FPRIMEAPP-FATALTRIGGER-001 | On `TRIGGER_FATAL` the component shall raise the `FatalTriggered` FATAL event once. | Unit Test |

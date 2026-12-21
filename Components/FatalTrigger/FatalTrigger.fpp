module FPrimeApp {

    @ Test support: raises a FATAL event or fails an assertion on command. It
    @ lets an operator or a test exercise the FATAL and assertion handling of
    @ the deployment on the task that dispatches the command, a task of the
    @ F Prime cFS application. Not for flight topologies.
    passive component FatalTrigger {

        @ Raise the FatalTriggered FATAL event
        sync command TRIGGER_FATAL()

        @ Fail an FW_ASSERT that carries the given value as its argument
        sync command TRIGGER_ASSERT(
            value: U32 @< Reported as the argument of the failed assertion
        )

        @ A FATAL was commanded
        event FatalTriggered() \
            severity fatal \
            format "FATAL commanded through TRIGGER_FATAL"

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

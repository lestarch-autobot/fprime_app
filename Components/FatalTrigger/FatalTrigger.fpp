module FPrimeApp {

    @ Raises a FATAL event on command. It lets an operator or a test exercise
    @ the FATAL handling of the deployment: the FATAL is announced on the task
    @ that dispatches the command, a task of the F Prime cFS application.
    passive component FatalTrigger {

        @ Raise the FatalTriggered FATAL event
        sync command TRIGGER_FATAL()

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

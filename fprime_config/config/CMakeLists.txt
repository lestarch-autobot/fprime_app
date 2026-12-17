####
# default/config/CMakeLists.txt:
#
# Sets a list of source files for cmake to process as part of autocoding.
####
register_fprime_config(
    CONFIGURATION_OVERRIDES
        "${CMAKE_CURRENT_LIST_DIR}/ComCfg.fpp"
        "${CMAKE_CURRENT_LIST_DIR}/CfsRouterCfg.fpp"
    INTERFACE
    # Create F Prime tasks as cFE ES child tasks so they are valid cFS tasks, and use OSAL for the
    # other Os services so F Prime sees cFS virtual paths and OSAL tracks its resources
    CHOOSES_IMPLEMENTATIONS
        Os_Task_Cfs
        Os_File_Cfs
        Os_Mutex_Cfs
        Os_CountingSemaphore_Cfs
        Os_RawTime_Cfs
        Os_Console_Cfs
    DEPENDS
        FPrimeCfs_CfsBridge_Types
        FPrimeCfs_CfsRouter
)

register_fprime_module(
    AUTOCODER_INPUTS
        "${CMAKE_CURRENT_LIST_DIR}/FatalTrigger.fpp"
    SOURCES
        "${CMAKE_CURRENT_LIST_DIR}/FatalTrigger.cpp"
)

### Unit Tests ###
register_fprime_ut(
    AUTOCODER_INPUTS
        "${CMAKE_CURRENT_LIST_DIR}/FatalTrigger.fpp"
    SOURCES
        "${CMAKE_CURRENT_LIST_DIR}/test/ut/FatalTriggerTestMain.cpp"
        "${CMAKE_CURRENT_LIST_DIR}/test/ut/FatalTriggerTester.cpp"
    DEPENDS
        Fw_Test # Test::UnitTestAssert, the non-aborting FW_ASSERT hook
    UT_AUTO_HELPERS
)

if (TARGET core_api)
    # cFS mission build: count the OSAL objects through the cFE core API, which includes OSAL
    set(OSAL_OBJECT_COUNTER "${CMAKE_CURRENT_LIST_DIR}/OsalObjectCounter.cpp")
else()
    # Standalone (unit test) build: no OSAL
    set(OSAL_OBJECT_COUNTER "${CMAKE_CURRENT_LIST_DIR}/test/ut/OsalObjectCounterStub.cpp")
endif()

register_fprime_module(
    AUTOCODER_INPUTS
        "${CMAKE_CURRENT_LIST_DIR}/OsalProbe.fpp"
    SOURCES
        "${CMAKE_CURRENT_LIST_DIR}/OsalProbe.cpp"
        "${OSAL_OBJECT_COUNTER}"
    DEPENDS
        Os
)
if (TARGET core_api)
    target_link_libraries(${FPRIME_CURRENT_MODULE} PUBLIC core_api)
endif()

### Unit Tests ###
register_fprime_ut(
    AUTOCODER_INPUTS
        "${CMAKE_CURRENT_LIST_DIR}/OsalProbe.fpp"
    SOURCES
        "${CMAKE_CURRENT_LIST_DIR}/test/ut/OsalProbeTestMain.cpp"
        "${CMAKE_CURRENT_LIST_DIR}/test/ut/OsalProbeTester.cpp"
    UT_AUTO_HELPERS
)

add_executable(core-common-iq-oscillator-tests
        OscillatorTest.cpp
)

target_link_libraries(core-common-iq-oscillator-tests
        PRIVATE
        GTest::gtest_main
        core-common-iq-pipeline-stage-oscillator
)

gtest_discover_tests(core-common-iq-oscillator-tests)

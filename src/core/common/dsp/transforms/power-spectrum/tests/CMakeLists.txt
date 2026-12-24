add_executable(core-common-dsp-power-spectrum-tests
        PowerSpectrumTest.cpp
)

target_link_libraries(core-common-dsp-power-spectrum-tests
        PRIVATE
        GTest::gtest_main
        core-common-dsp-transforms-power-spectrum
)

gtest_discover_tests(core-common-dsp-power-spectrum-tests)

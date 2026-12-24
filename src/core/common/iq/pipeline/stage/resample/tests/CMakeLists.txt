add_executable(core-common-iq-resample-tests
        ResamplerTest.cpp
)

target_link_libraries(core-common-iq-resample-tests
        PRIVATE
        GTest::gtest_main
        core-common-iq-pipeline-stage-resample
)

gtest_discover_tests(core-common-iq-resample-tests)

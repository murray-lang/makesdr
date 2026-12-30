add_executable(core-gpio-base-tests RotaryEncoderDirectionTest.cpp)

target_link_libraries(core-gpio-base-tests PRIVATE
        GTest::gtest_main
        core-gpio-base
        core-linux-time
        config-json
        ArduinoJson
)

gtest_discover_tests(core-gpio-base-tests)

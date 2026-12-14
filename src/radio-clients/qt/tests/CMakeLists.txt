add_executable(radio-clients-qt-tests
        QtRadioClientWithMocks.h
        QtRadioClientTest.cpp
)

# Enable automatic MOC processing
#set_target_properties(radio-clients-qt-tests PROPERTIES
#    AUTOMOC ON
#)

target_link_libraries(radio-clients-qt-tests
        PRIVATE
        GTest::gtest
        GTest::gmock
        radio-clients-qt
        settings-model-radio-iq-dual-split
        Qt6::Core
)

target_include_directories(radio-clients-qt-tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

gtest_discover_tests(radio-clients-qt-tests)
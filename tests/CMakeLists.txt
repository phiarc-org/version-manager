
include(FetchContent)

FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.18.0
        GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(googletest)

add_executable(PhiARC_VersionManager_Tests
        VersionNumberTest.cpp
)

target_link_libraries(PhiARC_VersionManager_Tests
        PRIVATE
        PhiARC::Version
        GTest::gtest_main
)

include(GoogleTest)

gtest_discover_tests(PhiARC_VersionManager_Tests)

add_test(
        NAME PhiARC_VersionManager_CMake_GetNumericVersionTest
        COMMAND
        ${CMAKE_COMMAND}
        -DMODULE_DIR=${PROJECT_SOURCE_DIR}/cmake/modules
        -P ${CMAKE_CURRENT_SOURCE_DIR}/GetNumericVersionTest.cmake
)

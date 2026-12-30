
cmake_minimum_required(VERSION 3.21)

if (NOT SEM_VERSION)
    set(SEM_VERSION "v0.1.0")
endif ()

include(cmake/modules/NumericVersion.cmake)
get_numeric_version("${SEM_VERSION}" NUMERIC_VERSION)

project(PhiARC_VersionManager
        VERSION ${NUMERIC_VERSION}
        DESCRIPTION "Version Manager"
        LANGUAGES CXX
)

list(APPEND CMAKE_MODULE_PATH
        "${CMAKE_CURRENT_SOURCE_DIR}/cmake/modules"
)

add_subdirectory(src)

include(CTest)
if (PROJECT_IS_TOP_LEVEL AND BUILD_TESTING)
    add_subdirectory(tests)
endif ()

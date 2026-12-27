
cmake_minimum_required(VERSION 3.21)

project(PhiARC_VersionManager
        VERSION 0.1.0
        DESCRIPTION "Version Manager"
        LANGUAGES CXX
)

add_subdirectory(src)

list(APPEND CMAKE_MODULE_PATH
        "${CMAKE_CURRENT_SOURCE_DIR}/cmake/phiarc"
)

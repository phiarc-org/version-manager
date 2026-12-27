
cmake_minimum_required(VERSION 3.21)

project(PhiARC_VersionManager
        VERSION 0.1.0
        DESCRIPTION "Version Manager"
        LANGUAGES CXX
)

add_library(PhiARC_VersionManager INTERFACE)

add_library(PhiARC::Version ALIAS PhiARC_VersionManager)

target_compile_features(PhiARC_VersionManager
        INTERFACE
        cxx_std_23
)

target_include_directories(PhiARC_VersionManager
        INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

list(APPEND CMAKE_MODULE_PATH
        "${CMAKE_CURRENT_SOURCE_DIR}/cmake/phiarc"
)

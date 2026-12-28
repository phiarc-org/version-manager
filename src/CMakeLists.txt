
add_library(PhiARC_VersionManager)

add_library(PhiARC::Version ALIAS PhiARC_VersionManager)

target_compile_features(PhiARC_VersionManager
        PUBLIC
        cxx_std_23
)

target_include_directories(PhiARC_VersionManager
        PUBLIC
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

target_sources(PhiARC_VersionManager
        PRIVATE
        VersionNumber.cpp
)

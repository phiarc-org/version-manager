# =============================================================
# Copyright (c) 2026 PhiARC Inc
# SPDX-License-Identifier: Apache-2.0
# https://gitlab.com/phiarc/version-manager
# =============================================================
# Path /tests/GetNumericVersionTest.cmake
# Tests for get_numeric_version().


if (NOT DEFINED MODULE_DIR)
    message(FATAL_ERROR "MODULE_DIR is not defined.")
endif ()

list(APPEND CMAKE_MODULE_PATH "${MODULE_DIR}")

include(NumericVersion)


function(assert_numeric_version SEM_VERSION EXPECTED)
    get_numeric_version("${SEM_VERSION}" ACTUAL)

    if (NOT ACTUAL STREQUAL EXPECTED)
        message(FATAL_ERROR
                "Version conversion failed:\n"
                "  Input:    ${SEM_VERSION}\n"
                "  Expected: ${EXPECTED}\n"
                "  Actual:   ${ACTUAL}"
        )
    endif ()
endfunction()


assert_numeric_version("0.0.0" "0.0.0.60000")
assert_numeric_version("1.2.3" "1.2.3.60000")
assert_numeric_version("10.20.30" "10.20.30.60000")


assert_numeric_version("1.2.3-alpha.0" "1.2.3.00000")
assert_numeric_version("1.2.3-alpha.1" "1.2.3.00001")
assert_numeric_version("1.2.3-alpha.9999" "1.2.3.09999")


assert_numeric_version("1.2.3-beta.1" "1.2.3.10001")
assert_numeric_version("1.2.3-beta.2" "1.2.3.10002")
assert_numeric_version("1.2.3-beta.9999" "1.2.3.19999")


assert_numeric_version("1.2.3-rc.1" "1.2.3.20001")
assert_numeric_version("1.2.3-rc.2" "1.2.3.20002")
assert_numeric_version("1.2.3-rc.9999" "1.2.3.29999")


message(STATUS "All GetNumericVersion tests passed.")

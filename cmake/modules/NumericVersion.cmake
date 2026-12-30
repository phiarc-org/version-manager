
include_guard(GLOBAL)

function(get_numeric_version SEM_VERSION NUMERIC_VERSION)
    message("GetVersion: Input ${SEM_VERSION}")
    set(version "${SEM_VERSION}")
    string(REGEX REPLACE "^v" "" version "${version}")
    if (version MATCHES "^(.*)-(alpha|beta|rc)\\.([0-9]+)$")
        set(base "${CMAKE_MATCH_1}")
        set(type "${CMAKE_MATCH_2}")
        set(number "${CMAKE_MATCH_3}")
    else ()
        set(base "${version}")
        set(type "")
        set(number "")
    endif ()

    message("GetVersion: Get ${base} ${type} ${number}")

    if (type STREQUAL "alpha")
        math(EXPR tweak "${number}")
    elseif (type STREQUAL "beta")
        math(EXPR tweak "10000 + ${number}")
    elseif (type STREQUAL "rc")
        math(EXPR tweak "20000 + ${number}")
    else ()
        set(tweak 60000)
    endif ()

    string(LENGTH "${tweak}" tweak_length)
    math(EXPR padding_length "5 - ${tweak_length}")
    if (padding_length GREATER 0)
        string(REPEAT "0" ${padding_length} padding)
        set(tweak "${padding}${tweak}")
    endif ()

    message("GetVersion: SetTweak ${tweak}")

    set(${NUMERIC_VERSION} "${base}.${tweak}" PARENT_SCOPE)

endfunction()

set(STAPIK_ALLOWED_DEPENDENCIES_core "")
set(STAPIK_ALLOWED_DEPENDENCIES_platform core)
set(STAPIK_ALLOWED_DEPENDENCIES_data core platform)
set(STAPIK_ALLOWED_DEPENDENCIES_net core platform)
set(STAPIK_ALLOWED_DEPENDENCIES_cloud core platform data net)
set(STAPIK_ALLOWED_DEPENDENCIES_ui core platform data net cloud)
set(STAPIK_ALLOWED_DEPENDENCIES_testing core)

function(stapik_add_module name)
    cmake_parse_arguments(PARSE_ARGV 1 module "" "" "SOURCES;DEPENDS")

    if (NOT DEFINED STAPIK_ALLOWED_DEPENDENCIES_${name})
        message(FATAL_ERROR "Unknown Stapik module '${name}'")
    endif ()

    foreach (dependency IN LISTS module_DEPENDS)
        if (NOT dependency IN_LIST STAPIK_ALLOWED_DEPENDENCIES_${name})
            message(FATAL_ERROR "Module '${name}' must not depend on '${dependency}'")
        endif ()
    endforeach ()

    add_library(stapik_${name} STATIC ${module_SOURCES})
    add_library(stapik::${name} ALIAS stapik_${name})
    target_compile_features(stapik_${name} PUBLIC cxx_std_23)

    set_target_properties(stapik_${name} PROPERTIES CXX_EXTENSIONS OFF)

    target_include_directories(stapik_${name} PUBLIC
            $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>)

    target_link_libraries(stapik_${name} PRIVATE stapik::options)

    foreach(dependency IN LISTS module_DEPENDS)
        target_link_libraries(stapik_${name} PUBLIC stapik::${dependency})
    endforeach()
endfunction()
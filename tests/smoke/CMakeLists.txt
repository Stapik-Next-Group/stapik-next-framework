set(smoke_modules core platform data net cloud testing)

if(STAPIK_BUILD_UI)
    list(APPEND smoke_modules ui)
endif()

foreach(module IN LISTS smoke_modules)
    set(smoke_source "${CMAKE_CURRENT_BINARY_DIR}/${module}_smoke.cpp")
    configure_file(smoke_test.cpp.in "${smoke_source}" @ONLY)

    add_executable(stapik_smoke_${module} "${smoke_source}")
    target_link_libraries(stapik_smoke_${module} PRIVATE stapik::${module} stapik::options)

    add_test(NAME smoke_${module} COMMAND stapik_smoke_${module})
endforeach()
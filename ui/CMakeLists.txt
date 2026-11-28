find_package(PkgConfig REQUIRED)
pkg_check_modules(gtkmm REQUIRED IMPORTED_TARGET gtkmm-4.0)

stapik_add_module(ui
        SOURCES src/compile_check.cpp
        DEPENDS core platform data net cloud)

target_link_libraries(stapik_ui PUBLIC PkgConfig::gtkmm)
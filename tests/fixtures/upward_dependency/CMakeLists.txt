cmake_minimum_required(VERSION 4.3)
project(upward-dependency LANGUAGES NONE)

include(${STAPIK_CMAKE_DIR}/StapikModule.cmake)

stapik_add_module(core DEPENDS data)
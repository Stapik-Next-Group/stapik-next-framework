if(WIN32)
    set(platform_sources src/windows/PlatformName.cpp)
else()
    set(platform_sources src/linux/PlatformName.cpp)
endif()

stapik_add_module(platform
        SOURCES src/CompileCheck.cpp ${platform_sources}
        DEPENDS core)
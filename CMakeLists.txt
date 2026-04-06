if(CONFIG_LED_STRIP_SDL)
    # led-strip-display rust library
    set(SDL2 ON)    # Native emulator only supports SDL2
    set(INTERFACE_LINK_SDL OFF) # Native emulator already links to SDL using pkg-config
    add_subdirectory(led-strip-display)

    # Native similator needs explicit linker and compiler options set
    get_target_property(LED_STRIP_DISPLAY_STATICLIB_LOCATION led_strip_display-static IMPORTED_LOCATION)
    cmake_path(GET LED_STRIP_DISPLAY_STATICLIB_LOCATION PARENT_PATH LED_STRIP_DISPLAY_STATICLIB_DIRECTORY)
    cmake_path(GET LED_STRIP_DISPLAY_STATICLIB_LOCATION FILENAME LED_STRIP_DISPLAY_STATICLIB_FILENAME)
    target_link_options(native_simulator INTERFACE "-L${LED_STRIP_DISPLAY_STATICLIB_DIRECTORY} -l:${LED_STRIP_DISPLAY_STATICLIB_FILENAME}")

    get_target_property(LED_STRIP_DISPLAY_HEADERS_DIRECTORIES led_strip_display INTERFACE_INCLUDE_DIRECTORIES)
    list(TRANSFORM LED_STRIP_DISPLAY_HEADERS_DIRECTORIES PREPEND "-I" OUTPUT_VARIABLE LED_STRIP_DISPLAY_HEADERS_DIRECTORIES_OPTIONS)
    target_compile_options(native_simulator INTERFACE "${LED_STRIP_DISPLAY_HEADERS_DIRECTORIES_OPTIONS}")

    add_dependencies(native_simulator led_strip_display)

    add_subdirectory(drivers/led_strip)
endif()

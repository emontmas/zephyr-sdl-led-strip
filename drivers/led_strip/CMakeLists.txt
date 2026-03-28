target_sources(native_simulator INTERFACE sdl_led_strip_bottom.c)

zephyr_library()
zephyr_library_sources(sdl_led_strip.c)

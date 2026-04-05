#ifndef SDL_LED_STRIP_BOTTOM_H
#define SDL_LED_STRIP_BOTTOM_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

int sdl_led_strip_init_bottom(void** display, size_t length, uint32_t led_per_row);
void sdl_led_strip_cleanup_bottom(void** display);
int sdl_led_strip_update_rgb_bottom(void* display, const void *pixels, size_t num_pixels);

#ifdef __cplusplus
}
#endif

#endif /* SDL_LED_STRIP_BOTTOM_H */

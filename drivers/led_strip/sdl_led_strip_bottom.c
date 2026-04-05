#include <led-strip-display.h>
#include "sdl_led_strip_bottom.h"

int sdl_led_strip_init_bottom(void** display, size_t length, uint32_t led_per_row)
{
	LEDStripDisplay* d = led_strip_display_new(length, led_per_row);
	if (!d) {
		return -1;
	}

	*display = d;
	return 0;
}

void sdl_led_strip_cleanup_bottom(void** display)
{
	if (*display) {
		led_strip_display_free(*display);
	}

	*display = NULL;
}

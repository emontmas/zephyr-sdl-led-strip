#define DT_DRV_COMPAT zephyr_sdl_led_strip

#include <zephyr/device.h>
#include <zephyr/logging/log.h>

#include <posix_native_task.h>
#include <nsi_tracing.h>

#include "sdl_led_strip_bottom.h"

LOG_MODULE_REGISTER(sdl_led_strip, CONFIG_LED_STRIP_LOG_LEVEL);

struct sdl_led_strip_data {
	void *display;
};

static int sdl_led_strip_init(const struct device *dev)
{
	struct sdl_led_strip_data *data = dev->data;

	if (sdl_led_strip_init_bottom(&data->display, 200, 30) != 0) {
		nsi_print_error_and_exit("Failed to create Led Strip SDL display");
		return -EIO;
	}

	return 0;
}

static void sdl_led_strip_cleanup(struct sdl_led_strip_data *data)
{
	sdl_led_strip_cleanup_bottom(&data->display);
}

#define SDL_LED_STRIP_DEFINE(n) \
	static struct sdl_led_strip_data led_strip_data##n = {0}; 						\
																					\
	DEVICE_DT_INST_DEFINE(n, &sdl_led_strip_init, NULL, &led_strip_data##n, NULL,	\
					POST_KERNEL, 90, NULL);											\
																					\
	static void sdl_led_strip_cleanup_##n(void)										\
	{																				\
		sdl_led_strip_cleanup(&led_strip_data##n);									\
	}																				\
																					\
	NATIVE_TASK(sdl_led_strip_cleanup_##n, ON_EXIT, 1);

DT_INST_FOREACH_STATUS_OKAY(SDL_LED_STRIP_DEFINE)

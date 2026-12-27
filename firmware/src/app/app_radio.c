/*
 * app_radio.c - the radio mode switch of the cloud build (see radio_mode.h)
 */

#include <errno.h>
#include <stdint.h>

#include <zephyr/logging/log.h>

#include "button.h"
#include "cloud_sync.h"
#include "radio_mode.h"
#include "radio_store.h"
#include "rgb_led.h"
#include "system_reboot.h"
#include "timing.h"

LOG_MODULE_DECLARE(app, LOG_LEVEL_INF);

#define MODE_GPS          0U
#define MODE_LTE          1U
#define RELEASE_POLL_MS   20
#define RELEASE_SETTLE_MS 200
#define BOOT_COLOR_MS     2000

static uint8_t mode = MODE_GPS;

static void set_led(uint8_t r, uint8_t g, uint8_t b)
{
	const int err = rgb_led_set(r, g, b);

	if (err < 0)
		LOG_WRN("rgb_led_set failed: %d", err);
}

bool radio_mode_load_gps_only(void)
{
	const int err = radio_store_load(&mode);

	if (err != 0 && err != -ENOENT)
		LOG_WRN("Could not read the radio mode: %d", err);

	LOG_INF("Radio mode: %s (button 1 switches)", mode == MODE_LTE ? "LTE" : "GPS only");

	/* White = GNSS only, yellow = LTE: the mode can be told without a console. */
	set_led(255, 255, mode == MODE_LTE ? 0 : 255);
	timing_sleep_ms(BOOT_COLOR_MS);

	return mode != MODE_LTE;
}

void radio_mode_switch(void)
{
	const uint8_t next = mode == MODE_LTE ? MODE_GPS : MODE_LTE;
	const int err = radio_store_save(next);

	if (err != 0) {
		LOG_ERR("Could not store the radio mode: %d", err);
		return;
	}
	LOG_INF("Switching to %s, release the button", next == MODE_LTE ? "LTE" : "GPS only");
	set_led(0, 0, 0);

	while (button_held())
		timing_sleep_ms(RELEASE_POLL_MS);
	timing_sleep_ms(RELEASE_SETTLE_MS);

	/* A reset without turning the modem off counts against its reset-loop limit. */
	cloud_sync_radio_off();
	system_reboot();
}

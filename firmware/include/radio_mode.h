/**
 * @file radio_mode.h
 * @brief Field-test switch between GNSS only and LTE, on the user button
 *
 * On the Thingy:91 X the modem shares one radio between LTE and GNSS, so a
 * network search can keep the receiver from ever getting a fix. The cloud
 * build tests them one at a time: the button stores the other mode and
 * reboots. GNSS only is the default.
 *
 * Without CONFIG_DRVF_CLOUD there is nothing to switch: the functions are
 * inline stubs and the button keeps driving the demo.
 */

#ifndef RADIO_MODE_H
#define RADIO_MODE_H

#include <stdbool.h>

#ifdef CONFIG_DRVF_CLOUD

/**
 * @brief Read the stored mode and show it on the log and the LED (blocks 2 s)
 * @return true if this boot must leave LTE off
 */
bool radio_mode_load_gps_only(void);

/**
 * @brief Store the other mode, turn the modem off and reboot
 *
 * Waits for the button to be released first: MCUboot enters its recovery
 * mode if the button is held during a reset. Returns only if the new mode
 * could not be stored.
 */
void radio_mode_switch(void);

#else /* !CONFIG_DRVF_CLOUD */

static inline bool radio_mode_load_gps_only(void)
{
	return false;
}

static inline void radio_mode_switch(void)
{
}

#endif /* CONFIG_DRVF_CLOUD */

#endif /* RADIO_MODE_H */

/**
 * @file radio_store.h
 * @brief Port that keeps the field-test radio mode across a reboot
 */

#ifndef RADIO_STORE_H
#define RADIO_STORE_H

#include <stdint.h>

/**
 * @brief Read the stored mode
 * @return 0 on success; -ENOENT if nothing was stored; another negative errno
 *         on a storage failure. @p mode is left untouched unless it returns 0.
 */
int radio_store_load(uint8_t *mode);

/**
 * @brief Store the mode
 * @return 0 on success; a negative errno on a storage failure
 */
int radio_store_save(uint8_t mode);

#endif /* RADIO_STORE_H */

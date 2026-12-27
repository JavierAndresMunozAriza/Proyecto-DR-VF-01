/*
 * radio_store_settings.c - radio mode storage on the Zephyr settings subsystem
 * (entry "drvf/radio"). See radio_store.h.
 */

#include <errno.h>
#include <string.h>

#include <zephyr/kernel.h>
#include <zephyr/settings/settings.h>

#include "radio_store.h"

#define SUBTREE "drvf"
#define NAME    "radio"
#define KEY     SUBTREE "/" NAME

struct load_request {
	uint8_t mode;
	int result;
};

static int read_entry(const char *name, size_t len, settings_read_cb read_cb, void *cb_arg,
		      void *param)
{
	struct load_request *req = param;
	ssize_t n;

	if (strcmp(name, NAME) != 0)
		return 0;
	if (len != sizeof(req->mode)) {
		req->result = -EINVAL;
		return 0;
	}

	n = read_cb(cb_arg, &req->mode, sizeof(req->mode));
	req->result = n == sizeof(req->mode) ? 0 : -EIO;
	return 0;
}

int radio_store_load(uint8_t *mode)
{
	struct load_request req = { .result = -ENOENT };
	int err = settings_subsys_init();

	if (err == 0)
		err = settings_load_subtree_direct(SUBTREE, read_entry, &req);
	if (err != 0)
		return err;
	if (req.result == 0)
		*mode = req.mode;
	return req.result;
}

int radio_store_save(uint8_t mode)
{
	const int err = settings_subsys_init();

	return err != 0 ? err : settings_save_one(KEY, &mode, sizeof(mode));
}

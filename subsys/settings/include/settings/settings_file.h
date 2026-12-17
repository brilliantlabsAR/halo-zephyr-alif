/*
 * Copyright (c) 2018 Nordic Semiconductor ASA
 * Copyright (c) 2015 Runtime Inc
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef __SETTINGS_FILE_H_
#define __SETTINGS_FILE_H_

#include <zephyr/toolchain.h>
#include <zephyr/settings/settings.h>

#ifdef __cplusplus
extern "C" {
#endif

#define SETTINGS_FILE_NAME_MAX 32 /* max length for settings filename */

struct settings_file {
	struct settings_store cf_store;
	const char *cf_name;	/* filename */
	int cf_maxlines;	/* max # of lines before compressing */
	int cf_lines;		/* private */
};

/* register file to be source of settings */
int settings_file_src(struct settings_file *cf);

/* settings saves go to a file */
int settings_file_dst(struct settings_file *cf);

/* Read the newest exact key. Return -ENOENT for a missing or deleted
 * setting. The caller must use scratch storage because read failure can
 * leave the value partially written. Length is valid only on success.
 */
int settings_file_read_value(const char *key, void *value, size_t capacity, size_t *length);

struct settings_file_update {
	const char *name;
	const void *value;
	size_t size;
};

/* Commit a group of settings records together. A zero-size value deletes
 * that exact key. The file-backed destination retains all unrelated records.
 */
int settings_file_save_many(const struct settings_file_update *items, size_t count);

void settings_mount_file_backend(struct settings_file *cf);

__deprecated static inline void settings_mount_fs_backend(struct settings_file *cf)
{
	settings_mount_file_backend(cf);
}

#ifdef __cplusplus
}
#endif

#endif /* __SETTINGS_FILE_H_ */

#ifndef CD_CORE_H
#define CD_CORE_H

#include <stddef.h>

#include "types.h"

void store_init(Store *store);

Event *store_get(Store *store, const char *eid);

int store_add(Store *store, const char *eid, const char *src, int sev, int conf);

int store_remove(Store *store, const char *eid);

int store_snapshot(Store *store);

int store_restore(Store *store, int *restored);

int run_tag(Store *store, const char *eid, const char *tag, size_t cap, char *out);

int run_rank(Store *store, const char *arg, size_t cap, char *out);

int run_stats(Store *store, size_t cap, char *out);

int run_line(Store *store, const char *line, char *out, int cap);

int read_line(char *buf, int cap, int *eof_flag);

#endif

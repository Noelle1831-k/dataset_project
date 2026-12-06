#ifndef ALGO_H
#define ALGO_H

#include "types.h"

int snap_is_full(const Snap *s);
void snap_label(const Snap *s, char *buf, size_t cap);
long long snap_savings(const Snap *s);
int volume_ratio(const Volume *v);
int volume_has_full(const Volume *v);
void volume_totals(const Volume *v, long long *logical, long long *stored);
long long volume_savings(const Volume *v);
int parse_uint(const char *text, long long *out);
long long stored_bytes(long long logical, int ratio);
long long compression_gain(long long size, int ratio);
int restore_cost(const Volume *v, long long sid, long long *cost);
long long checksum(long long cost, long long logical);
int limit_clamp(long long limit, long long *cap);
Volume *rank_best(Volume **vols, int n);
int split_tokens(const char *line, char tokens[MAX_TOKENS][32], int *ntok);
int is_blank(const char *line);

#endif

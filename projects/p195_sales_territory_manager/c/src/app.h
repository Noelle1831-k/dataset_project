#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ID_LEN 32
#define MAX_NAME_LEN 96
#define MAX_ABS_INT 1000000LL
#define MAX_SALES 100000000LL
#define HISTORY_LIMIT 8192
#define MAX_FIELD_LEN 128
#define MAX_FIELDS 4
#define MAX_TAIL_LEN 256
#define MAX_CMD_LEN 64

typedef struct {
    char rid[MAX_ID_LEN + 1];
    char name[MAX_NAME_LEN + 1];
    int active;
} Rep;

typedef struct {
    char tid[MAX_ID_LEN + 1];
    char name[MAX_NAME_LEN + 1];
    long long quota;
    char region[MAX_ID_LEN + 1];
    long long sales;
    char rep[MAX_ID_LEN + 1];
} Terr;

typedef struct {
    Rep *reps;
    int rep_count;
    int rep_cap;
    Terr *terrs;
    int terr_count;
    int terr_cap;
} Store;

typedef struct {
    Rep *reps;
    int rep_count;
    Terr *terrs;
    int terr_count;
} Snapshot;

typedef struct {
    Snapshot *items;
    int count;
    int cap;
} History;

void app_copy_str(char *dst, int cap, const char *src);

void prs_head_rest(const char *line, char *cmd, int cmd_cap, char *rest, int rest_cap);
int prs_split_fields(const char *rest, int want, char fields[][MAX_FIELD_LEN], int field_cap, char *tail, int tail_cap);
int prs_parse_int(const char *tok, long long *out);
int prs_parse_non_negative(const char *tok, long long *out);
int prs_valid_id(const char *tok);
int prs_valid_region(const char *tok);
int prs_valid_name(const char *text);

void store_init(Store *st);
void store_free(Store *st);
Rep *store_find_rep(Store *st, const char *rid);
Terr *store_find_terr(Store *st, const char *tid);
int store_add_rep(Store *st, const char *rid, const char *name);
int store_add_terr(Store *st, const char *tid, const char *name, long long quota, const char *region);
int store_drop_rep(Store *st, const char *rid);
int store_assigned_count(Store *st, const char *rid);
int store_snapshot(const Store *st, Snapshot *out);
int store_restore(Store *st, const Snapshot *snap);
void snapshot_free(Snapshot *snap);

void hist_init(History *h);
void hist_free(History *h);
int hist_push(History *h, const Snapshot *snap);
int hist_undo(History *h, Store *st, long long count, long long *replayed);

void mut_add_rep(Store *st, History *h, const char *rest);
void mut_add_terr(Store *st, History *h, const char *rest);
void mut_assign(Store *st, History *h, const char *rest);
void mut_record(Store *st, History *h, const char *rest);
void mut_unassign(Store *st, History *h, const char *rest);
void mut_set_active(Store *st, History *h, const char *rest);
void mut_del_rep(Store *st, History *h, const char *rest);

void qry_terr_line(const Terr *item, char *out, int cap);
void qry_all(Store *st);
void qry_rep(Store *st, const char *rid);
void qry_region(Store *st, const char *region);
void qry_one(Store *st, const char *tid);
void qry_cmd(Store *st, const char *rest);

long long rank_attainment(const Terr *item);
void rank_cmd(Store *st, const char *rest);

void ana_median(const long long *values, int n, long long *out);
void ana_stats(Store *st, const char *rest);

#endif

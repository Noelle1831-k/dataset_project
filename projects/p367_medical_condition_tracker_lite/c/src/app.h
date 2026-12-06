#ifndef APP_H
#define APP_H

#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NAME_LIMIT 40
#define SEV_MIN 0
#define SEV_MAX 10
#define DUR_MIN 0
#define DUR_MAX 100000
#define MAX_TOKENS 64
#define MAX_ITEMS 4096
#define HISTORY_CAP 8192
#define RES_MAX_LINES 1102
#define RES_LINE_LEN 100
#define STATUS_ACTIVE 0
#define STATUS_RESOLVED 1
#define FILTER_ALL 2

typedef struct {
    int severity;
    int duration;
    char symptom[NAME_LIMIT + 1];
} LogEntry;

typedef struct {
    int id;
    char name[NAME_LIMIT + 1];
    int severity;
    int duration;
    char symptom[NAME_LIMIT + 1];
    int status;
    LogEntry *logs;
    int logCount;
    int logCap;
} Condition;

typedef struct {
    Condition *items;
    int count;
    int nextId;
} Snapshot;

typedef struct {
    Condition *items;
    int count;
    int cap;
    int nextId;
} Store;

typedef struct {
    char command[10];
    Snapshot snap;
} HistoryEntry;

typedef struct {
    HistoryEntry *entries;
    int count;
    int cap;
    int applied;
} History;

typedef struct {
    int ok;
    int count;
    char lines[RES_MAX_LINES][RES_LINE_LEN];
} Result;

/* parser.c */
int tokenize(char *line, char **tokens, int maxTokens);
int is_token(const char *text);
int parse_strict_int(const char *text, int lo, int hi, int *out);
int parse_positive(const char *text, int *out);
int parse_filter(const char *text, int *valid);
int need_args(int count, int want);
void res_reset(Result *res);
void res_err(Result *res, const char *code);
void res_add(Result *res, const char *fmt, ...);

/* store.c */
void store_init(Store *store);
void cond_free(Condition *cond);
void cond_copy(Condition *dst, const Condition *src);
int store_find(Store *store, int cid);
int store_name_taken(Store *store, const char *name);
int store_insert(Store *store, const Condition *src);
int store_remove(Store *store, int cid);
void store_reset(Store *store);
Snapshot snapshot_make(Store *store);
void snapshot_free(Snapshot *snap);
void store_restore(Store *store, const Snapshot *snap);

/* mutations.c */
void handle_add(Store *store, History *history, char **tokens, int count, Result *res);
void handle_log(Store *store, History *history, char **tokens, int count, Result *res);
void handle_update(Store *store, History *history, char **tokens, int count, Result *res);
void handle_resolve(Store *store, History *history, char **tokens, int count, Result *res);
void handle_del(Store *store, History *history, char **tokens, int count, Result *res);

/* history.c */
void history_init(History *history);
void history_record(Store *store, History *history, const char *command);
int history_depth(const History *history);
void history_undo(Store *store, History *history, int count, Result *res);

/* query.c */
const char *status_name(int status);
void handle_list(Store *store, History *history, char **tokens, int count, Result *res);
void handle_trend(Store *store, History *history, char **tokens, int count, Result *res);

/* ranking.c */
int rank_before(const Condition *a, const Condition *b);
long long composite_score(const Condition *cond);
void handle_rank(Store *store, History *history, char **tokens, int count, Result *res);
int best_index(Store *store, int *indices, int n);
int collect_indices(Store *store, int mode, int *indices);

/* analytics.c */
void handle_stats(Store *store, History *history, char **tokens, int count, Result *res);

/* main.c */
void dispatch(Store *store, History *history, char **tokens, int count, Result *res);

#endif

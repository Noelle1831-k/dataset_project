#ifndef APP_H
#define APP_H

#include <ctype.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CAP_TASKS 512
#define CAP_DEPS 32
#define CAP_HISTORY 100
#define MAX_ID 999999
#define MAX_DUR 100000
#define MAX_DEADLINE 1000000
#define MAX_TOKENS 16

typedef struct {
    int id;
    int dur;
    int prio;
    int deadline;
    int deps[CAP_DEPS];
    int ndeps;
} Task;

typedef struct {
    Task tasks[CAP_TASKS];
    int count;
} Store;

typedef struct {
    Store frames[CAP_HISTORY];
    int head;
    int len;
} History;

/* parser.c */
int tok_split(char *line, char **tokens, int max_tokens);
int parse_uint(const char *text, int *value);
int in_range(int value, int low, int high);
int parse_deps(const char *text, int self_id, int *out, int *nout);
void format_deps(const int *deps, int ndeps, char *out, int cap);

/* store.c */
void store_init(Store *store);
int store_count(const Store *store);
int store_index(const Store *store, int id);
int store_has(const Store *store, int id);
int store_insert(Store *store, const Task *task);
int store_replace(Store *store, int index, const Task *task);
int store_remove(Store *store, int id);
void store_restore(Store *dst, const Store *src);

/* history.c */
void history_init(History *history);
void history_record(History *history, const Store *store);
int history_can_undo(const History *history);
int history_undo(History *history, Store *store);
int history_depth(const History *history);

/* mutations.c */
int mut_check_fields(char **raw, int nraw, int self_id, Task *out);
const char *mut_add(Store *store, History *history, char **raw, int nraw);
const char *mut_update(Store *store, History *history, char **raw, int nraw);
const char *mut_delete(Store *store, History *history, char **raw, int nraw);

/* query.c */
void query_render_task(const Task *task);
int query_list(const Store *store);
int query_filter(const Store *store, int prio_min, int dl_max);

/* ranking.c */
int rank_top(const Store *store, int k);
int plan_run(const Store *store, int now, int *makespan, int *late);

/* analytics.c */
void analytics_stats(const Store *store);

#endif

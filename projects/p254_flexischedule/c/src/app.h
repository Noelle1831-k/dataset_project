#ifndef FLEXI_APP_H
#define FLEXI_APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

#define MAX_TASKS 128
#define MAX_HIST 64
#define MAX_TOKENS 12
#define MAX_TOKEN_LEN 64
#define MAX_LINES 4096
#define MAX_LINE_LEN 160

typedef struct {
    int tid;
    char name[MAX_TOKEN_LEN];
    int dur;
    int prio;
    int fixed;
} Task;

typedef struct {
    int work;
    int brk;
    int count;
    Task tasks[MAX_TASKS];
} Snapshot;

typedef struct {
    char cmd[16];
    Snapshot snap;
} HistEntry;

typedef struct {
    Task tasks[MAX_TASKS];
    int count;
    int work;
    int brk;
    int applied;
    int limit;
} Store;

typedef struct {
    HistEntry entries[MAX_HIST];
    int count;
} History;

typedef struct {
    char items[MAX_TOKENS][MAX_TOKEN_LEN];
    int count;
} Args;

typedef struct {
    char text[MAX_LINES][MAX_LINE_LEN];
    int count;
} Lines;

void lines_init(Lines *out);
void lines_addf(Lines *out, const char *fmt, ...);
int split_args(const char *line, Args *out);
void to_upper(char *text);
int is_int(const char *text);
int to_int(const char *text, int *out);
int parse_range(const char *text, int low, int high, int *out);
int parse_positive(const char *text, int *out);
int parse_flag(const char *text, int *out);
int valid_name(const char *text);

void store_init(Store *store);
int store_size(const Store *store);
Task *store_find(Store *store, int tid);
int store_has(const Store *store, int tid);
int store_insert(Store *store, const Task *task);
int store_remove(Store *store, int tid);
void store_snapshot(const Store *store, Snapshot *snap);
void store_restore(Store *store, const Snapshot *snap);
int store_ids_sorted(const Store *store, int *ids);
int store_capacity(const Store *store);

void history_init(History *hist);
void history_push(History *hist, const char *cmd, const Store *store);
int history_empty(const History *hist);
int history_undo(History *hist, Store *store, char *label);
int history_depth(const History *hist);

void apply_setday(Store *store, History *hist, const Args *args, Lines *out);
void apply_add(Store *store, History *hist, const Args *args, Lines *out);
void apply_upd(Store *store, History *hist, const Args *args, Lines *out);
void apply_del(Store *store, History *hist, const Args *args, Lines *out);
int dispatch_mutation(Store *store, History *hist, const char *cmd, const Args *args, Lines *out);
int is_mutation(const char *cmd);

void run_query(Store *store, const Args *args, Lines *out);

int rank_candidates(Store *store, Task *queue);
int fits(int work, int used, int brk, int dur, int placed_count);
void render_plan(Store *store, Lines *out);
int top_k(Store *store, int k, Task *picked);

typedef struct {
    int active;
    int total;
    int mean;
    int max_dur;
    int fixed;
    int prio_sum;
} Summary;

Summary summarize(Store *store);
void stats_line(Store *store, char *buf);
void hist_line(Store *store, History *hist, char *buf);
void render_stats(Store *store, const char *mode, Lines *out);

#endif

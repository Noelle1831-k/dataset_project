#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TASKS 256
#define MAX_HISTORY 100
#define STATUS_PENDING 0
#define STATUS_PLANNED 1
#define STATUS_DONE 2
#define MAX_MAGNITUDE 1000000000000000LL
#define TOKEN_LEN 64
#define MAX_TOKENS 8

typedef struct {
    char id[20];
    long long dur;
    long long prio;
    long long deadline;
    int status;
    long long start;
    long long end;
    long long progress;
} Task;

typedef struct {
    Task tasks[MAX_TASKS];
    int count;
} Snapshot;

typedef struct {
    Task tasks[MAX_TASKS];
    int count;
    Snapshot hist[MAX_HISTORY];
    int hist_head;
    int hist_count;
} Store;

int tokenize_line(const char *line, char tokens[][TOKEN_LEN], int max_tokens);
bool parse_int(const char *text, long long *out);
bool in_range(long long value, long long low, long long high);
bool valid_id(const char *text);

Task make_task(const char *id, long long dur, long long prio, long long deadline);
Store *store_new(void);
void store_free(Store *state);
int find_index(const Store *state, const char *id);
Task *at(Store *state, int index);
int append_task(Store *state, Task task);
bool remove_at(Store *state, int index);
void snapshot_store(const Store *state, Snapshot *snap);
void restore_store(Store *state, const Snapshot *snap);

void push_history(Store *state, const Snapshot *snap);
int history_depth(const Store *state);
const char *undo(Store *state);
void clear_history(Store *state);

const char *do_add(Store *state, const char **args, int argc);
const char *do_upd(Store *state, const char **args, int argc);
const char *do_del(Store *state, const char **args, int argc);
const char *do_plan(Store *state, const char **args, int argc);
const char *do_done(Store *state, const char **args, int argc);
bool overlaps_interval(const Store *state, int skip, long long start, long long end);

const char *status_name(int code);
void format_task(const Task *task, char *buf, size_t cap);
int count_status(const Store *state, int code);
int collect_sorted(const Store *state, Task *out, int cap);

long long score_task(const Task *task);
int ranked_tasks(const Store *state, long long limit, Task *out, int cap);

long long mean_duration(const Task *tasks, int n);
long long median_duration(const Task *tasks, int n);
long long planned_span(const Task *tasks, int n, long long *minutes);
long long utilization(const Task *tasks, int n);
void stats_line(const Store *state, char *buf, size_t cap);

#endif

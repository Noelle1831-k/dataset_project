#ifndef TASKMASTER_APP_H
#define TASKMASTER_APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TASKS 200
#define MAX_HISTORY 100
#define MAX_NAME 20

typedef struct {
    int tid;
    char name[MAX_NAME + 4];
    int priority;
    int duration;
    int deadline;
    int status;
    int start;
    int finish;
} Task;

typedef struct {
    Task tasks[MAX_TASKS];
    int count;
} Store;

typedef struct {
    Task frames[MAX_HISTORY][MAX_TASKS];
    int sizes[MAX_HISTORY];
    int head;
    int count;
} History;

typedef struct {
    Task slots[MAX_TASKS];
    int slot_count;
    int missed;
    int cursor;
} ScheduleResult;

bool parse_int(const char *text, int low, int high, int *out);
bool valid_name(const char *text);
int tokenize_line(char *line, char **tokens, int capacity);
bool valid_mode(const char *text);
const char *status_token(int status);

void store_init(Store *store);
int store_size(const Store *store);
Task *store_find(Store *store, int tid);
bool store_add(Store *store, const Task *task);
bool store_remove(Store *store, int tid);
void store_snapshot(const Store *store, Task *out, int *count);
void store_restore(Store *store, const Task *snapshot, int count);

const char *add_task(Store *store, int tid, const char *name, int priority, int duration, int deadline);
const char *update_task(Store *store, int tid, int priority, int duration, int deadline);
const char *done_task(Store *store, int tid, int actual);
const char *delete_task(Store *store, int tid);
void schedule_tasks(Store *store, int start, ScheduleResult *result);

void history_init(History *history);
int history_size(const History *history);
void history_record(History *history, const Task *snapshot, int count);
bool history_undo(History *history, Store *store);

int ranking_pressure(const Task *task);
int ranking_compare(const Task *left, const Task *right);
void ranking_sort_ptrs(Task **items, int count);

bool query_matches(const Task *task, const char *mode);
int query_filter(Store *store, const char *mode, Task **out, int capacity);
int query_list(Store *store, const char *mode, int limit, Task **out);
int count_status(Store *store, int status);

int analytics_median(const Store *store);
int analytics_basis_points(int numerator, int denominator);
void analytics_print_stats(const Store *store);

#endif

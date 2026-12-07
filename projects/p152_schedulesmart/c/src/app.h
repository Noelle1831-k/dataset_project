#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TASKS 512
#define HISTORY_LIMIT 96
#define DAY_CAPACITY 480
#define HORIZON_DAYS 365
#define DURATION_LIMIT 1440
#define MAX_TOKENS 10
#define MAX_TOKEN_LEN 96

typedef struct {
    char id[16];
    char name[32];
    int dur;
    int deadline;
    int prio;
} Task;

typedef struct {
    Task items[MAX_TASKS];
    int count;
} Store;

typedef struct {
    Task items[MAX_TASKS];
    int count;
} Snapshot;

typedef struct {
    Snapshot frames[HISTORY_LIMIT];
    int count;
} History;

typedef struct {
    int day;
    int start;
    int end;
    char id[16];
} Slot;

typedef struct {
    Slot assignments[MAX_TASKS];
    int assign_count;
    Task late[MAX_TASKS];
    int late_count;
    int used_days;
} PlanResult;

typedef struct {
    int score;
    char id[16];
} Scored;

typedef struct {
    char id[16];
    int slack;
    bool found;
} Tightest;

typedef struct {
    int heavy;
    int urgent;
} LoadInfo;

typedef struct {
    char items[MAX_TOKENS][MAX_TOKEN_LEN];
    int count;
} Tokens;

bool is_space_char(char ch);
bool is_lower_char(char ch);
bool is_upper_char(char ch);
bool is_digit_char(char ch);
void tokenize_line(const char *line, Tokens *out);
bool parse_strict_int(const char *text, int *out);
bool is_valid_id(const char *text);
bool is_valid_name(const char *text);
bool in_range(int value, int low, int high);

void store_init(Store *store);
int store_count(const Store *store);
int store_index_of(const Store *store, const char *id);
Task *store_find(Store *store, const char *id);
bool store_is_full(const Store *store);
bool store_add(Store *store, const char *id, const char *name, int dur, int deadline, int prio);
void store_remove_at(Store *store, int position);
void store_snapshot(const Store *store, Snapshot *out);
void store_restore(Store *store, const Snapshot *snap);

void history_clear(History *history);
int history_depth(const History *history);
void history_record(History *history, const Store *store);
bool history_undo(History *history, Store *store);

void cmd_add(Store *store, History *history, const Tokens *tokens);
void cmd_update(Store *store, History *history, const Tokens *tokens);
void cmd_delete(Store *store, History *history, const Tokens *tokens);
void cmd_undo(Store *store, History *history, const Tokens *tokens);

int sum_durations(const Store *store);
void sorted_durations(const Store *store, int *values, int *size);
void priority_counts(const Store *store, int counts[5]);
Tightest tightest_slack(const Store *store);
LoadInfo classify_load(const Store *store);
int next_free_day(const int *used, int deadline, int dur, int capacity);

int composite_score(const Task *task);
bool urgency_less(const Task *first, const Task *second);
void ranked(const Store *store, int limit, Scored *out, int *out_count);
void plan_schedule(const Store *store, int capacity, PlanResult *out);

int median_of(const int *values, int size);
int days_required(int total);
void print_stats(const Store *store);

void dispatch_command(Store *store, History *history, const Tokens *tokens);

#endif

#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MEMBERS 512
#define MAX_TASKS 1024
#define MAX_ENTRIES 4096
#define ID_LEN 24
#define TOKEN_MAX 24

#define STATUS_PENDING 0
#define STATUS_ACTIVE 1
#define STATUS_DONE 2

typedef struct {
    char ident[ID_LEN];
    char skill[ID_LEN];
    int rate;
    int busy;
    char task[ID_LEN];
    int completed;
} Member;

typedef struct {
    char ident[ID_LEN];
    char skill[ID_LEN];
    int duration;
    int priority;
    char dep[ID_LEN];
    int status;
    char member[ID_LEN];
    long long cost;
} Task;

typedef struct {
    long long budget;
    long long spent;
    long long day;
    Member members[MAX_MEMBERS];
    int member_count;
    Task tasks[MAX_TASKS];
    int task_count;
} Store;

typedef struct {
    int kind;
    char id[ID_LEN];
    char task[ID_LEN];
    char member[ID_LEN];
    long long cost;
    long long day;
} Entry;

typedef struct {
    Entry entries[MAX_ENTRIES];
    int count;
} History;

void store_reset(Store *store, long long budget);
Member *store_find_member(Store *store, const char *ident);
Task *store_find_task(Store *store, const char *ident);
Member *store_add_member(Store *store, const char *ident, const char *skill, int rate);
Task *store_add_task(Store *store, const char *ident, const char *skill, int duration, int priority, const char *dep);
void store_drop_member(Store *store, const char *ident);
void store_drop_task(Store *store, const char *ident);
bool store_dep_done(const Store *store, const Task *task);
long long store_remaining(const Store *store);
const char *status_name(int status);

int tokenize_line(char *line, char **tokens, int max_tokens);
bool parse_int(const char *text, long long *out);
bool parse_positive(const char *text, int *out);
bool parse_non_negative(const char *text, long long *out);
bool parse_ident(const char *text, char *out);
bool parse_priority(const char *text, int *out);

const char *mut_add_member(Store *store, const char *ident, const char *skill, int rate);
const char *mut_add_task(Store *store, const char *ident, const char *skill, int duration, int priority, const char *dep);
const char *mut_assign(Store *store, const char *task_id, const char *member_id);
const char *mut_start(Store *store, const char *task_id);
const char *mut_complete(Store *store, const char *task_id);

void history_clear(History *history);
void history_add_member(History *history, const char *ident);
void history_add_task(History *history, const char *ident);
void history_assign(History *history, const char *task_id, const char *member_id);
void history_start(History *history, const char *task_id, const char *member_id, long long cost, long long day);
void history_complete(History *history, const char *task_id, const char *member_id);
const char *history_undo(Store *store, History *history);

const char *query_dispatch(Store *store, char **args, int nargs);
const char *rank_dispatch(Store *store, const char *kind, int limit);
const char *stats_report(const Store *store);

#endif

#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TASKS 64
#define MAX_HISTORY 256
#define ID_LIMIT 16
#define NAME_LIMIT 24
#define MAX_TOKENS 16
#define TOKEN_CAP 40
#define LINE_CAP 160
#define REPORT_LINES 12
#define DAY_MINUTES 1440

typedef struct {
    char id[ID_LIMIT + 1];
    char name[NAME_LIMIT + 1];
    int priority;
    int duration;
    int slot;
} Task;

typedef struct {
    char kind[8];
    char id[ID_LIMIT + 1];
    int has_prev;
    Task prev;
} Record;

typedef struct {
    Task tasks[MAX_TASKS];
    int count;
    Record history[MAX_HISTORY];
    int history_len;
    long seq;
} Store;

typedef struct {
    char id[ID_LIMIT + 1];
    int start;
    int end;
} ScheduleItem;

void trim_text(const char *raw, char *out);
int split_tokens(const char *line, char tokens[][TOKEN_CAP]);
int is_word(const char *token, int limit);
int is_id(const char *token);
int is_name(const char *token);
int parse_int(const char *token, long long *out);
int parse_ranged(const char *token, int low, int high, int *out);

void store_init(Store *db);
int task_count(Store *db);
Task *find_task(Store *db, const char *id);
void make_task(Task *task, const char *id, const char *name, int priority, int duration, int slot);
int insert_task(Store *db, const Task *task);
int remove_task(Store *db, const char *id);
int all_tasks(Store *db, Task *out);

const char *add_task(Store *db, char args[][TOKEN_CAP], int nargs);
const char *update_task(Store *db, char args[][TOKEN_CAP], int nargs);
const char *delete_task(Store *db, char args[][TOKEN_CAP], int nargs);

void record_action(Store *db, const Record *entry);
int history_size(Store *db);
int projected_count(Store *db, int count);
void apply_inverse(Store *db, const Record *entry);
const char *undo_actions(Store *db, int count, int *done);

int filter_tasks(Store *db, int min_priority, Task *out);
void plan_tasks(Store *db, ScheduleItem *items, int *count, int *makespan);
int overlapping(const Task *left, const Task *right);
int overlap_pairs(Store *db);

int top_k(Store *db, int limit, Task *out);

void stats_lines(Store *db, char lines[][LINE_CAP], int *count);

void dispatch(Store *db, char tokens[][TOKEN_CAP], int ntokens);
int run(void);

#endif

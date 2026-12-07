#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define SLOT_MIN 5
#define DAY_MIN 1440
#define MAX_TASKS 120
#define MAX_RECORDS 2048
#define MAX_TOKENS 96
#define TOKEN_CAP 256
#define TITLE_CAP 65
#define INT_LIMIT 1000000000

typedef struct {
    int tid;
    char title[TITLE_CAP];
    int prio;
    int start;
    int dur;
} Task;

typedef struct {
    Task tasks[MAX_TASKS];
    int count;
} Store;

typedef struct {
    int op;
    int tid;
    Task task;
} Record;

typedef struct {
    Record records[MAX_RECORDS];
    int len;
    int undo_count;
} History;

typedef struct {
    int prio;
    int mins;
    int count;
} Score;

/* parser.c */
char *trim_line(char *text);
int tokenize(char *line, char **parts, int max_parts);
bool parse_int(const char *text, int *out);
bool parse_uint(const char *text, int *out);
bool valid_title(const char *title);
void join_title(char **parts, int nparts, int head, char *out, size_t cap);
void to_lower_copy(const char *text, char *out, size_t cap);
bool text_contains_ci(const char *hay, const char *needle);

/* store.c */
int task_end(const Task *task);
void store_init(Store *st);
int store_find(const Store *st, int tid);
Task *store_get(Store *st, int tid);
bool store_exists(const Store *st, int tid);
void store_insert(Store *st, const Task *task);
bool store_remove(Store *st, int tid, Task *out);
bool store_overlaps(const Store *st, int start, int dur, int ignore_id);
int store_free_minutes(const Store *st);

/* history.c */
void history_init(History *hist);
bool history_can_undo(const History *hist);
void history_record_add(History *hist, int tid);
void history_record_restore(History *hist, const Task *task);
bool history_undo(History *hist, Store *st);

/* query.c */
bool parse_window(char **parts, int nparts, int *lo, int *hi, const char **err);
void list_order(Task *rows, int n);
int range_scan(Store *st, int lo, int hi, Task *rows);
int keyword_scan(Store *st, const char *needle, Task *rows);
void format_task(const Task *task, char *out, size_t cap);

/* ranking.c */
int top_k(Store *st, int k, Task *rows);
int plan_window(Store *st, int lo, int hi, Task *selected, int *prio, int *count, int *minutes);

/* analytics.c */
int median_minutes(int *durations, int n);
int conflicted_tasks(Store *st);
void stats_report(Store *st);

/* mutations.c */
bool check_slot(int prio, int start, int dur, const char **err);
void do_add(Store *st, History *hist, char **args, int nargs);
void do_upd(Store *st, History *hist, char **args, int nargs);
void do_del(Store *st, History *hist, char **args, int nargs);
void do_undo(Store *st, History *hist, char **args, int nargs);

#endif

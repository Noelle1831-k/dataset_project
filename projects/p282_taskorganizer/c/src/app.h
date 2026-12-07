#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 12
#define TOKEN_LEN 64
#define MAX_TASKS 1024
#define MAX_RECORDS 100
#define MAX_LINE 200
#define MAX_OUT 1026

typedef struct {
    char id[17];
    int prio;
    int dur;
    int start;
    int deadline;
    int progress;
    char tag[25];
} Task;

typedef struct {
    Task tasks[MAX_TASKS];
    int count;
} Store;

typedef struct {
    char id[17];
    bool existed;
    Task old;
} Record;

typedef struct {
    Record records[MAX_RECORDS];
    int count;
} Journal;

typedef struct {
    char id[17];
    int eff_start;
    int eff_end;
    int slack;
} PlanEntry;

int split_line(const char *line, char tokens[][TOKEN_LEN], int max_tokens);
bool is_ascii_alnum(char ch);
bool valid_id(const char *tok);
bool valid_tag(const char *tok);
bool parse_int(const char *tok, int *out);
bool parse_int_in(const char *tok, int low, int high, int *out);

const char *status_of(const Task *task);
Task *find_task(Store *store, const char *id);
const Task *find_task_const(const Store *store, const char *id);
bool insert_task(Store *store, const Task *task);
bool remove_task(Store *store, const char *id);
bool replace_task(Store *store, const char *id, const Task *task);
int sorted_tasks(const Store *store, Task *out, int cap);

bool validate_slot(int prio, int dur, int start, int deadline);
void handle_add(Store *store, Journal *journal, char tokens[][TOKEN_LEN], int nargs, char *out, int cap);
void handle_update(Store *store, Journal *journal, char tokens[][TOKEN_LEN], int nargs, char *out, int cap);
void handle_progress(Store *store, Journal *journal, char tokens[][TOKEN_LEN], int nargs, char *out, int cap);
void handle_delete(Store *store, Journal *journal, char tokens[][TOKEN_LEN], int nargs, char *out, int cap);

void push_record(Journal *journal, const char *id, bool existed, const Task *old);
bool undo_last(Store *store, Journal *journal, char *out_id, int cap);

void task_row(const Task *task, char *out, int cap);
bool select_tasks(const Store *store, char tokens[][TOKEN_LEN], int nargs, Task *out, int cap, int *out_count, const char **err);

int score_of(const Task *task);
int rank_tasks(const Store *store, int limit, Task *out, int cap);
int plan_slots(const Store *store, PlanEntry *out, int cap);

int median_value(int *values, int count);
void best_task_id(const Store *store, char *out, int cap);
void stats_lines(const Store *store, char lines[][MAX_LINE], int *out_count);

int dispatch(Store *store, Journal *journal, char tokens[][TOKEN_LEN], int ntokens, char lines[][MAX_LINE]);

#endif

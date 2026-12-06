#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TASKS 4096
#define MAX_HISTORY 16384
#define MAX_ARGS 16
#define MAX_ID_LEN 12
#define MAX_TITLE_LEN 24
#define MAX_LINE 512
#define MAX_OUT_LINES 8192
#define MAX_OUT_WIDTH 1024

typedef struct {
    char id[MAX_ID_LEN + 1];
    char title[MAX_TITLE_LEN + 1];
    int priority;
    int start;
    int duration;
} Task;

typedef struct {
    char op[8];
    Task task;
} HistoryRecord;

typedef struct {
    Task tasks[MAX_TASKS];
    int count;
    int seq;
} TaskStore;

typedef struct {
    HistoryRecord records[MAX_HISTORY];
    int count;
} HistoryStack;

typedef struct {
    int n;
    int minutes;
    int mean;
    int util;
    int hi;
    int lo;
} Stats;

typedef struct {
    int total;
    Task chosen[MAX_TASKS];
    int chosen_count;
} PlanResult;

typedef struct {
    char lines[MAX_OUT_LINES][MAX_OUT_WIDTH];
    int count;
} Output;

typedef struct {
    char left[MAX_ID_LEN + 1];
    char right[MAX_ID_LEN + 1];
} IdPair;

int end_of(const Task *task);
int tokenize_line(char *line, char **tokens, int max_tokens);
bool parse_int(const char *tok, int *out);
bool check_id(const char *tok);
bool check_title(const char *tok);
bool check_priority(int value);
bool check_slot(int start, int duration);
bool check_window(int start, int end);

void store_init(TaskStore *store);
int store_find(const TaskStore *store, const char *id);
Task *store_get(TaskStore *store, const char *id);
void store_put(TaskStore *store, const Task *task);
bool store_remove(TaskStore *store, const char *id);

void history_push(HistoryStack *hist, const char *op, const Task *task);
int history_pop(HistoryStack *hist, HistoryRecord *out);

void do_add(TaskStore *store, HistoryStack *hist, int argc, char **argv, Output *out);
void do_update(TaskStore *store, HistoryStack *hist, int argc, char **argv, Output *out);
void do_delete(TaskStore *store, HistoryStack *hist, int argc, char **argv, Output *out);
void do_undo(TaskStore *store, HistoryStack *hist, Output *out);

int list_window(const TaskStore *store, int start, int end, Task *rows, int max_rows);
bool overlap_pair(const Task *a, const Task *b);
int conflict_pairs(const TaskStore *store, IdPair *pairs, int max_pairs);

int task_score(const Task *task);
int rank_topk(const TaskStore *store, int k, Task *rows, int max_rows);
void plan_window(const TaskStore *store, int start, int end, PlanResult *result);

Stats summarize(const TaskStore *store);
void stats_line(const TaskStore *store, Output *out);

void out_init(Output *out);
void out_add(Output *out, const char *text);
void handle_line(TaskStore *store, HistoryStack *hist, char *line, Output *out);

#endif

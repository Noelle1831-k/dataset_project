#ifndef TIMEPLAN_APP_H
#define TIMEPLAN_APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MIN_INT (-1000000000)
#define MAX_INT 1000000000
#define MAX_TASKS 256
#define MAX_HISTORY 4096
#define MAX_TOKENS 16
#define TOKEN_LEN 96
#define LINE_LEN 256
#define INPUT_LEN 1024
#define MAX_ROWS 300

typedef struct {
    int id;
    int deadline;
    int duration;
    int priority;
    int progress;
    int done;
} Task;

typedef struct {
    char kind[8];
    Task snapshot;
} Action;

typedef struct {
    Task tasks[MAX_TASKS];
    int task_count;
    Action actions[MAX_HISTORY];
    int action_count;
} Store;

typedef struct {
    int count;
    int open;
    int done;
    int load;
    int avg_progress;
    int avg_priority;
    int max_priority;
    int overdue;
} Stats;

typedef struct {
    char lines[MAX_ROWS][LINE_LEN];
    int count;
} Rows;

int tokenize_line(const char *line, char tokens[][TOKEN_LEN], int capacity);
int parse_int(const char *token, int *value);
int valid_id(int value);
int valid_mode(const char *mode);
int parse_range(char tokens[][TOKEN_LEN], int count, int *low, int *high);
void upper_copy(const char *source, char *target);
void lower_copy(const char *source, char *target);
void rows_init(Rows *rows);
void rows_add(Rows *rows, const char *line);

int find_task(const Store *store, int task_id);
int insert_task(Store *store, const Task *task);
int erase_task_at(Store *store, int index, Task *removed);
int restore_task(Store *store, const Task *task);
void push_action(Store *store, const char *kind, const Task *task);
int pop_action(Store *store, Action *action);

const char *add_task(Store *store, int task_id, int deadline, int duration, int priority);
const char *update_task(Store *store, int task_id, int deadline, int duration, int priority);
const char *delete_task(Store *store, int task_id);
const char *complete_task(Store *store, int task_id);

void record_action(Store *store, const char *kind, const Task *task);
int undo_actions(Store *store, int count);

int task_matches(const Task *task, const char *mode, int low, int high);
void format_task(const Task *task, char *buffer);
void list_rows(const Store *store, const char *mode, int low, int high, Rows *rows);

int compare_tasks(const void *left_ptr, const void *right_ptr);
int schedule_order(const Store *store, Task *ordered);

Stats build_stats(const Store *store, int now);
void stats_rows(const Store *store, int now, Rows *rows);

void schedule_rows(const Store *store, int horizon, Rows *rows);
void dispatch(Store *store, char tokens[][TOKEN_LEN], int count, Rows *rows);

#endif

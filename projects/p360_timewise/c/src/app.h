#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TASKS 400
#define MAX_TOKENS 96
#define TOKEN_LEN 96
#define HISTORY_LIMIT 1000
#define TITLE_LEN 96

#define KIND_ADD 0
#define KIND_UPDATE 1
#define KIND_DEL 2
#define KIND_DONE 3

typedef struct {
    int id;
    int priority;
    int duration;
    int deadline;
    int done;
    char title[TITLE_LEN];
} Task;

typedef struct {
    Task items[MAX_TASKS];
    int count;
} Store;

typedef struct {
    int valid;
    Task task;
} Snapshot;

typedef struct {
    int kind;
    int id;
    Snapshot snapshot;
} Record;

typedef struct {
    Record stack[HISTORY_LIMIT];
    int depth;
} History;

typedef struct {
    int total;
    int todo;
    int done;
    int duration_sum;
    int avg_priority;
    int median_duration;
    int min_deadline;
} Stats;

int tokenize_line(const char *line, char tokens[][TOKEN_LEN], int max_tokens);
int parse_int(const char *text, int *out);
int in_range(int value, int low, int high);
int normalize_title(char tokens[][TOKEN_LEN], int start, int count, char *out);
int parse_add(char tokens[][TOKEN_LEN], int count, Task *out);
int parse_update(char tokens[][TOKEN_LEN], int count, int *id, int *priority, int *duration, int *deadline);
int parse_id_arg(char tokens[][TOKEN_LEN], int count, int *out);
int parse_status(const char *text, char *out);

Task *find_task(Store *db, int id);
int has_task(Store *db, int id);
int insert_task(Store *db, const Task *task);
int remove_task(Store *db, int id, Task *out);
int replace_task(Store *db, const Task *task);
int sort_ids(Store *db, int *ids);

void add_task(Store *db, History *hist, char tokens[][TOKEN_LEN], int count);
void update_task(Store *db, History *hist, char tokens[][TOKEN_LEN], int count);
void delete_task(Store *db, History *hist, char tokens[][TOKEN_LEN], int count);
void complete_task(Store *db, History *hist, char tokens[][TOKEN_LEN], int count);

void record(History *hist, int kind, int id, const Task *snapshot);
void undo(Store *db, History *hist);

int matches(const Task *task, const char *status, int low, int high);
int filter_tasks(Store *db, const char *status, int low, int high, Task *out);
void handle_query(Store *db, char tokens[][TOKEN_LEN], int count);

int score_of(const Task *task);
int ranked_tasks(Store *db, int limit, Task *out);
int candidate_tasks(Store *db, Task *out);
void handle_rank(Store *db, char tokens[][TOKEN_LEN], int count);
void handle_plan(Store *db, char tokens[][TOKEN_LEN], int count);

int median_duration(const Task *tasks, int count);
Stats compute_stats(Store *db);
void handle_stats(Store *db);

#endif

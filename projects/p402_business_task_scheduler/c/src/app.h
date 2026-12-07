#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TASKS 2000
#define HISTORY_LIMIT 500
#define MAX_TOKENS 16
#define ID_HIGH 1000000
#define TITLE_LIMIT 32

typedef struct {
    int id;
    char title[TITLE_LIMIT + 1];
    char assignee[TITLE_LIMIT + 1];
    int priority;
    int deadline;
    int effort;
    int progress;
} Task;

typedef struct {
    char kind[12];
    int task_id;
    int old_priority;
    int old_deadline;
    int old_effort;
    int old_progress;
    char old_assignee[TITLE_LIMIT + 1];
    Task snapshot;
} Entry;

typedef struct {
    Task tasks[MAX_TASKS];
    int count;
    Entry history[HISTORY_LIMIT];
    int history_size;
    int dropped;
} Store;

int split_line(char *line, char **tokens, int max_tokens);
bool parse_int(const char *text, int *out);
const char *parse_domain(const char *text, int low, int high, int *out);
bool is_word(const char *text, int limit);
void upper_word(const char *src, char *dest, size_t size);
const char *parse_status(const char *text);
void emit_error(const char *code);

void make_task(Task *task, int task_id, const char *title, const char *assignee, int priority, int deadline, int effort);
void init_store(Store *state);
const char *status_of(const Task *task);
int find_index(const Store *state, int task_id);
Task *find_task(Store *state, int task_id);
int insert_task(Store *state, const Task *task);
Task remove_at(Store *state, int index);

void apply_add(Store *state, char **tokens, int count);
void apply_update(Store *state, char **tokens, int count);
void apply_assign(Store *state, char **tokens, int count);
void apply_progress(Store *state, char **tokens, int count);
void apply_del(Store *state, char **tokens, int count);

void record_event(Store *state, const char *kind, int task_id, const Task *before);
void undo(Store *state);

void list_tasks(Store *state, char **tokens, int count);

int compare_tasks(const void *left, const void *right);
int collect_candidates(Store *state, const char *member_filter, Task *pool);
int score_of(const Task *task);
void rank_tasks(Store *state, char **tokens, int count);

void stats(Store *state, char **tokens, int count);
void sched(Store *state, char **tokens, int count);

void dispatch(Store *state, char **tokens, int count);

#endif

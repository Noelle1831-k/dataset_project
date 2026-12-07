#ifndef TIMEPLANPLUS_APP_H
#define TIMEPLANPLUS_APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TASKS 160
#define MAX_HABITS 48
#define MAX_UNDO 64
#define NAME_LEN 24
#define MAX_TOKENS 8
#define LINE_LEN 1024
#define OUT_LEN 65536

typedef struct {
    char id[NAME_LEN];
    int prio;
    int deadline;
    int start;
    int dur;
    int done;
    int used;
} Task;

typedef struct {
    char name[NAME_LEN];
    int count;
    int streak;
    int best;
    int used;
} Habit;

typedef struct {
    Task tasks[MAX_TASKS];
    Habit habits[MAX_HABITS];
} Snapshot;

typedef struct {
    Task tasks[MAX_TASKS];
    Habit habits[MAX_HABITS];
    Snapshot undo[MAX_UNDO];
    Snapshot redo[MAX_UNDO];
    int undo_len;
    int redo_len;
} AppState;

typedef struct {
    char id[NAME_LEN];
    Task task;
    int left;
} Row;

typedef struct {
    char id[NAME_LEN];
    int cursor;
    int left;
} Placed;

typedef struct {
    Placed placed[MAX_TASKS];
    Row skipped[MAX_TASKS];
    int placed_len;
    int skipped_len;
    int used;
} PlanResult;

typedef struct {
    int count;
    int done;
    int open;
    int total_dur;
    int total_done;
    int durations[MAX_TASKS];
    int habits;
    int habit_sum;
    int best_streak;
} Totals;

typedef struct {
    char tokens[MAX_TOKENS][LINE_LEN];
    int count;
} TokenList;

void split_line(const char *line, TokenList *out);
int parse_integer(const char *text, int *value);
const char *check_bounded(const char *text, int low, int high, int *value);
int valid_id(const char *text);
const char *check_id(const char *text, char *out);

void state_init(AppState *state);
int task_is_done(const Task *task);
int task_remaining(const Task *task);
Task *find_task(AppState *state, const char *id);
Habit *habit_entry(AppState *state, const char *name);
void clone_state(const AppState *state, Snapshot *snapshot);
void restore_state(AppState *state, const Snapshot *snapshot);

void do_add(AppState *state, const TokenList *args, char *out, size_t cap);
void do_upd(AppState *state, const TokenList *args, char *out, size_t cap);
void do_del(AppState *state, const TokenList *args, char *out, size_t cap);
void do_log(AppState *state, const TokenList *args, char *out, size_t cap);
void do_habit(AppState *state, const TokenList *args, char *out, size_t cap);

void push_snapshot(AppState *state);
void do_undo(AppState *state, char *out, size_t cap);
void do_redo(AppState *state, char *out, size_t cap);

int collect_tasks(const AppState *state, const char *status, Row *rows, int cap);
int open_candidates(const AppState *state, Row *rows, int cap);
void compute_totals(const AppState *state, Totals *totals);

int top_compare(const Row *left, const Row *right);
void rank_tasks(Row *rows, int count);
void sort_for_plan(Row *rows, int count);
void pick_within(const Row *rows, int count, int budget, PlanResult *result);

int median_int(const int *values, int count);
void format_stats(const AppState *state, char *out, size_t cap);
void format_plan(const AppState *state, int budget, char *out, size_t cap);
void format_top(const AppState *state, int limit, char *out, size_t cap);

#endif

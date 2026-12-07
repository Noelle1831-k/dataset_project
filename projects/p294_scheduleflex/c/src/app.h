#ifndef APP_H
#define APP_H

#include <ctype.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TASKS 256
#define MAX_BREAKS 64
#define MAX_HISTORY 4096
#define MAX_TOKENS 16
#define ID_LEN 20
#define TITLE_LEN 30

typedef struct {
    char id[ID_LEN];
    char title[TITLE_LEN];
    long long priority;
    long long duration;
    long long deadline;
    long long start;
} Task;

typedef struct {
    long long start;
    long long end;
} BreakSlot;

typedef struct {
    char op[8];
    char id[ID_LEN];
    char title[TITLE_LEN];
    long long priority;
    long long duration;
    long long deadline;
    long long start;
    int index;
    long long open_min;
    long long close_min;
} UndoEntry;

typedef struct {
    Task tasks[MAX_TASKS];
    int task_count;
    BreakSlot breaks[MAX_BREAKS];
    int break_count;
    long long open_min;
    long long close_min;
    UndoEntry history[MAX_HISTORY];
    int history_count;
} Store;

typedef struct {
    int pos;
    Task *task;
    long long score;
} RankRow;

int split_tokens(char *line, char *tokens[], int max_tokens);
bool valid_id(const char *text);
bool valid_title(const char *text);
bool parse_int(const char *text, long long low, long long high, long long *out);

void init_store(Store *st);
Task *find_task(Store *st, const char *id);
int find_index(Store *st, const char *id);
bool break_overlap(Store *st, long long start, long long end);
bool slot_free(Store *st, long long start, long long end, const char *ignore_id);
long long blocked_end(Store *st, long long start, long long end, const char *ignore_id);
long long usable_capacity(Store *st);
bool breaks_outside(Store *st, long long open_min, long long close_min);
bool placements_outside(Store *st, long long open_min, long long close_min);

const char *add_task(Store *st, const char *id, const char *title, long long priority,
                     long long duration, long long deadline);
const char *delete_task(Store *st, const char *id);
const char *place_task(Store *st, const char *id, long long start, const char *op);
const char *set_hours(Store *st, long long open_min, long long close_min);
const char *add_break(Store *st, long long start, long long end);
long long overrun_minutes(const Task *task);

void record_undo(Store *st, const UndoEntry *entry);
int history_depth(Store *st);
const char *undo_last(Store *st);

int by_start(Store *st, Task *rows[], int max_rows);
int range_query(Store *st, long long low, long long high, Task *rows[], int max_rows);

long long urgency(const Task *task);
int rank_pending(Store *st, long long want, RankRow *rows, int max_rows);
long long find_earliest_slot(Store *st, const Task *task);

long long median_duration(Store *st);
long long mean_priority(Store *st);
long long utilisation_bp(long long booked, long long capacity);
void stats_line(Store *st, char *buffer, size_t capacity);

#endif

#ifndef TIMESCHEDULER_APP_H
#define TIMESCHEDULER_APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CAPACITY 500
#define HISTORY_LIMIT 50
#define TOKEN_MAX 64
#define MAX_TOKENS 16

typedef struct {
    char id[17];
    char name[25];
    int priority;
    int duration;
    int deadline;
    int status;
    int start;
    int end;
} Task;

typedef struct {
    char command[12];
    Task *tasks;
    int task_count;
    int last_start;
    int last_end;
    int last_used;
    bool has_plan;
} HistoryEntry;

typedef struct {
    Task *tasks;
    int count;
    HistoryEntry history[HISTORY_LIMIT];
    int history_count;
    int last_start;
    int last_end;
    int last_used;
    bool has_plan;
} State;

State *create_state(void);
void destroy_state(State *state);
int find_index(const State *state, const char *id);
Task *find_task(State *state, const char *id);
bool insert_task(State *state, const Task *task);
bool remove_task(State *state, const char *id);
void clear_schedule(State *state);
int snapshot_tasks(const State *state, Task **out);
void restore_state(State *state, const HistoryEntry *entry);

void record_history(State *state, const char *command);
bool undo_history(State *state, char *command, size_t capacity);

bool tokenize_line(const char *line, char tokens[MAX_TOKENS][TOKEN_MAX],
                   int *count);
bool parse_integer(const char *text, long long *value);
bool parse_uint(const char *text, long long low, long long high,
                long long *value);
bool valid_id(const char *text);
bool valid_title(const char *text);
bool valid_add_args(char tokens[MAX_TOKENS][TOKEN_MAX], int count);
bool parse_window(char tokens[MAX_TOKENS][TOKEN_MAX], int count, int *start,
                  int *end);

bool is_pending(const Task *task);
bool is_done(const Task *task);
bool is_scheduled(const Task *task);
Task **pending_tasks(State *state, int *count);
int count_done(State *state);
int count_scheduled(const State *state);
Task **schedule_order(State *state, int *count);

long long urgency_score(const Task *task);
void command_rank(State *state, char tokens[MAX_TOKENS][TOKEN_MAX], int count);

void command_add(State *state, char tokens[MAX_TOKENS][TOKEN_MAX], int count);
void command_update(State *state, char tokens[MAX_TOKENS][TOKEN_MAX], int count);
void command_delete(State *state, char tokens[MAX_TOKENS][TOKEN_MAX], int count);
void command_complete(State *state, char tokens[MAX_TOKENS][TOKEN_MAX],
                      int count);
void command_plan(State *state, char tokens[MAX_TOKENS][TOKEN_MAX], int count);

void command_stats(State *state, char tokens[MAX_TOKENS][TOKEN_MAX], int count);

#endif

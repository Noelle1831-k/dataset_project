#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TASKS 256
#define MAX_TOKENS 10
#define MAX_ID 16
#define MAX_TAG 12
#define STACK_LIMIT 200

typedef enum { ST_ACTIVE = 0, ST_DONE = 1, ST_MISSED = 2 } TaskState;

typedef struct {
    char id[MAX_ID + 1];
    int prio;
    int minutes;
    int deadline;
    char tag[MAX_TAG + 1];
    int spent;
    int rem;
    TaskState state;
} Task;

typedef struct {
    int capacity;
    int day;
    int score;
    int used;
    Task tasks[MAX_TASKS];
    int count;
} State;

typedef struct {
    char label[8];
    State *saved;
} Entry;

typedef struct {
    Entry entries[STACK_LIMIT];
    int count;
} History;

bool is_blank(const char *line);
int tokenize(char *line, char *tokens[], int max);
bool is_id(const char *text);
bool is_tag(const char *text);
bool parse_int(const char *text, int lo, int hi, int *out);
bool parse_tag_filter(const char *text);

void state_init(State *st, int capacity);
Task *find_task(State *st, const char *id);
void task_make(Task *task, const char *id, int prio, int minutes, int deadline,
               const char *tag);
void state_copy(State *dst, const State *src);
void state_restore(State *dst, const State *src);
int count_state(const State *st, TaskState wanted);
int active_count(const State *st);

void history_push(History *hist, const State *st, const char *label);
int history_undo(State *st, History *hist, char *label_out);
void history_clear(History *hist);

bool task_less(const Task *a, const Task *b);
int order_active(State *st, int *idx, int max);
void cmd_rank(State *st, int k);

void cmd_add(State *st, History *hist, char *args[], int argc);
void cmd_update(State *st, History *hist, char *args[], int argc);
void cmd_del(State *st, History *hist, char *args[], int argc);
void cmd_step(State *st, History *hist, char *args[], int argc);

void cmd_list(State *st, const char *filter);
void cmd_state(State *st, const History *hist);

void cmd_stats(State *st);
void cmd_tags(State *st);

#endif

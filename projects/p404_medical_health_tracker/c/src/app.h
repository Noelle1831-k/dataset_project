#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 4096
#define MAX_HISTORY 8192
#define MAX_TOKENS 16

#define FIELD_STEPS 0
#define FIELD_SLEEP 1
#define FIELD_CALORIES 2
#define FIELD_STRESS 3

typedef struct {
    long long id;
    long long date;
    long long steps;
    long long sleep;
    long long calories;
    long long stress;
} Record;

typedef enum {
    ACTION_ADD,
    ACTION_UPDATE,
    ACTION_DELETE
} ActionKind;

typedef struct {
    ActionKind kind;
    long long id;
    int field;
    long long old_value;
    Record saved;
} Action;

typedef struct {
    Record records[MAX_RECORDS];
    int count;
    Action history[MAX_HISTORY];
    int history_count;
} State;

void state_init(State *state);
int state_find(const State *state, long long id);
int state_size(const State *state);
bool state_put(State *state, const Record *record);
bool state_remove(State *state, long long id);
int state_snapshot(const State *state, Record *out);
int record_score(const Record *record);
long long record_field(const Record *record, int field);
void record_set(Record *record, int field, long long value);

bool is_integer(const char *token);
bool parse_integer(const char *token, long long *value);
bool parse_date(const char *token, long long *value);
bool parse_bounded(const char *token, long long low, long long high,
                   long long *value);
int split_line(char *line, char **tokens, int capacity);
int field_index(const char *token);

void cmd_add(State *state, char **args, int argc);
void cmd_update(State *state, char **args, int argc);
void cmd_del(State *state, char **args, int argc);

void push_history(State *state, const Action *action);
void cmd_undo(State *state, char **args, int argc);

int range_collect(const State *state, long long start, long long end,
                  Record *out);
void cmd_list(State *state, char **args, int argc);

void cmd_rank(State *state, char **args, int argc);

void cmd_stats(State *state, char **args, int argc);

#endif

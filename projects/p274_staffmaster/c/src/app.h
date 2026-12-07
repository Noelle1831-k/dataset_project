#ifndef STAFFMASTER_APP_H
#define STAFFMASTER_APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMPLOYEES 200
#define MAX_TOKEN 32
#define MAX_WORDS 12
#define MAX_HISTORY 64

typedef struct {
    char eid[MAX_TOKEN];
    char name[MAX_TOKEN];
    char role[8];
    int skill;
    int salary;
    int morale;
    char task[12];
    int hours;
} Employee;

typedef struct {
    int capacity;
    int budget;
    int week;
    bool ready;
    Employee employees[MAX_EMPLOYEES];
    int count;
} State;

typedef struct {
    int capacity;
    int budget;
    int week;
    char label[8];
    Employee employees[MAX_EMPLOYEES];
    int count;
} Snapshot;

typedef struct {
    int count;
    Snapshot snapshots[MAX_HISTORY];
} History;

void set_error(const char *code);
const char *get_error(void);
int split_line(const char *line, char words[][MAX_TOKEN], int max_words);
bool parse_int(const char *token, int low, int high, int *out);
bool valid_token(const char *token);
void normalize_upper(const char *input, char *output);
bool parse_role(const char *token, char *output);
bool parse_task(const char *token, char *output);
int clamp_int(int value, int low, int high);
int task_bonus(const char *task);

State fresh_state(int capacity, int budget);
int find_employee(const State *state, const char *eid);
void add_employee(State *state, const Employee *employee);
void remove_at(State *state, int index);
int payroll_total(const State *state);

bool require_ready(const State *state);
bool cmd_hire(State *state, char words[][MAX_TOKEN], int nwords);
bool cmd_act(State *state, char words[][MAX_TOKEN], int nwords);
bool cmd_fire(State *state, const char *eid);
bool cmd_tick(State *state, int weeks, int *payroll);

void history_init(History *history);
void history_make_snapshot(const State *state, const char *label, Snapshot *snapshot);
void history_push(History *history, const Snapshot *snapshot);
bool history_restore(History *history, State *state, char *label, size_t label_size);
void history_reset(History *history);

int filter_employees(const State *state, const char *role_token,
                     const char *min_skill_token, const char *min_morale_token,
                     Employee *found);

int productivity(const Employee *employee);
int rank_employees(const State *state, Employee *output);
void top_line(const State *state, int count, char *output, size_t output_size);

int average_values(const int *values, int count);
void stats_line(const State *state, char *output, size_t output_size);
void state_line(const State *state, char *output, size_t output_size);
void filter_line(const Employee *found, int count, char *output, size_t output_size);
void tick_line(const State *state, int payroll, char *output, size_t output_size);

#endif

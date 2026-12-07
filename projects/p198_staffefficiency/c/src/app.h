#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMPLOYEES 16
#define MAX_HISTORY 16
#define WORD_LEN 16
#define TOKEN_LIMIT 16
#define LINE_LIMIT 8192

enum {
    ERR_NONE = 0,
    ERR_ARG = 1,
    ERR_NOT_INIT = 2,
    ERR_DUP = 3,
    ERR_CAP = 4,
    ERR_NOEMP = 5,
    ERR_BUSY = 6,
    ERR_BUDGET = 7,
    ERR_STATE = 8,
    ERR_CMD = 9
};

typedef struct {
    int id;
    char role[WORD_LEN + 1];
    int skill;
    int perf;
    int wage;
    int trainings;
    int completed;
    char task[WORD_LEN + 1];
    int priority;
    int effort;
} Employee;

typedef struct {
    int budget;
    int step;
    int emp_count;
    Employee employees[MAX_EMPLOYEES];
} Snapshot;

typedef struct {
    char label[WORD_LEN + 1];
    Snapshot snap;
} HistoryEntry;

typedef struct {
    int budget;
    int capacity;
    int step;
    int initialized;
    int emp_count;
    Employee employees[MAX_EMPLOYEES];
    int hist_count;
    HistoryEntry history[MAX_HISTORY];
} State;

typedef struct {
    int count;
    int budget;
    int capacity;
    int step;
    int avg_skill;
    int avg_perf;
    int median_skill;
    int wage;
    int active;
    int completed;
    int trainings;
    int best;
} Stats;

int tokenize_line(char *line, char *tokens[], int max_tokens);
int token_count_is(int count, int expected);
int parse_int_token(const char *token, int low, int high, int *out);
int parse_word_token(const char *token, char *out, int max_len);
const char *err_name(int code);

void state_init(State *st, int budget, int capacity);
Employee *find_employee(State *st, int emp_id);
int remove_employee(State *st, int emp_id);
void employee_copy(Employee *dst, const Employee *src);
int collect_sorted(State *st, Employee **out);
int total_wage(State *st);
int active_tasks(State *st);

void history_record(State *st, const char *label);
int history_undo(State *st, char *label_out);

int do_hire(State *st, int emp_id, const char *role, int skill, int wage);
int do_assign(State *st, int emp_id, const char *task, int priority, int effort);
int do_feedback(State *st, int emp_id, int delta, int *perf_out);
int do_train(State *st, int emp_id, int program, int *skill_out);
int do_fire(State *st, int emp_id);
int do_tick(State *st, int *completed_out);

void format_employee(const Employee *emp, char *buffer, size_t size);
int list_records(State *st, Employee **out);
int query_role(State *st, const char *role, Employee **out);

int efficiency(const Employee *emp);
int ranked(State *st, int limit, Employee **out, int *scores);

int median_value(const int *values, int count);
void analyze(State *st, Stats *out);
void stats_line(State *st, char *buffer, size_t size);

#endif

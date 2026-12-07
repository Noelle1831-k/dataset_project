#ifndef OWB_COMMON_H
#define OWB_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>
#include <errno.h>
#include <stdarg.h>

#define MAX_EMPLOYEES 256
#define MAX_TASKS 512
#define MAX_ARGS 8
#define JOURNAL_LIMIT 800
#define OUT_MAX 300
#define OUT_WIDTH 512

typedef enum { ST_OK = 0, ST_SYNTAX, ST_ARG, ST_RANGE, ST_DUPLICATE,
               ST_NOT_FOUND, ST_OVERLOAD, ST_EMPTY } StatusCode;

typedef struct { char key[16]; char value[64]; } Arg;
typedef struct { Arg items[MAX_ARGS]; int count; } Args;
typedef struct { char lines[OUT_MAX][OUT_WIDTH]; int count; } OutBuf;

typedef struct {
    char emp_id[32];
    char name[48];
    int64_t capacity;
    int64_t skill;
} Employee;

typedef struct {
    char task_id[32];
    char emp_id[32];
    int64_t effort;
    int64_t priority;
    int done;
} Task;

typedef struct {
    Employee employees[MAX_EMPLOYEES];
    int emp_count;
    Task tasks[MAX_TASKS];
    int task_count;
} Registry;

typedef struct {
    Registry **frames;
    int len;
    int limit;
} Journal;

typedef struct {
    const Employee *employee;
    int64_t load;
    int64_t value;
} Ranked;

const char *status_text(StatusCode status);
void out_reset(OutBuf *out);
void out_add(OutBuf *out, const char *format, ...);

StatusCode lex_parse_line(const char *line, char *command, Args *args);
StatusCode lex_int(const char *raw, int64_t low, int64_t high, int64_t *value);
StatusCode lex_id(const char *raw, char *value);
StatusCode lex_name(const char *raw, char *value);
StatusCode lex_status(const char *raw, int *value);
const char *lex_get(const Args *args, const char *key);
bool lex_has(const Args *args, const char *key);
StatusCode lex_reject_extra(const Args *args, const char *const *allowed, int count);

void dom_make_employee(Employee *employee, const char *emp_id, const char *name,
                       int64_t capacity, int64_t skill);
void dom_make_task(Task *task, const char *task_id, const char *emp_id,
                   int64_t effort, int64_t priority);
int64_t dom_active_effort(const Registry *registry, const char *emp_id);
int64_t dom_utilization(int64_t load, int64_t capacity);
bool dom_has_room(const Employee *employee, int64_t current_load, int64_t effort);

bool reg_add_employee(Registry *registry, const Employee *employee);
bool reg_add_task(Registry *registry, const Task *task);
Employee *reg_employee(Registry *registry, const char *emp_id);
Task *reg_task(Registry *registry, const char *task_id);
int64_t reg_load(const Registry *registry, const char *emp_id);
int reg_counts(const Registry *registry, int64_t *employees, int64_t *tasks, int64_t *open_tasks);
int reg_sorted_employees(const Registry *registry, const Employee **items, int capacity);
bool reg_remove_task(Registry *registry, const char *task_id);
int reg_remove_employee(Registry *registry, const char *emp_id);

StatusCode jrn_init(Journal *journal, int limit);
bool jrn_record(Journal *journal, const Registry *registry);
StatusCode jrn_rollback(Journal *journal, Registry *registry, int64_t steps, OutBuf *out);
void jrn_free(Journal *journal);

StatusCode ops_register(Registry *registry, Journal *journal, const Args *args, OutBuf *out);
StatusCode ops_assign(Registry *registry, Journal *journal, const Args *args, OutBuf *out);
StatusCode ops_update(Registry *registry, Journal *journal, const Args *args, OutBuf *out);
StatusCode ops_remove(Registry *registry, Journal *journal, const Args *args, OutBuf *out);

int64_t met_mean(const int64_t *values, int count);
int64_t met_median(const int64_t *values, int count);
int64_t met_percentile90(const int64_t *values, int count);
void met_summary(const Registry *registry, const int64_t *loads, int count, char *buffer, size_t size);
void met_employee(const Employee *employee, int64_t load, char *buffer, size_t size);

StatusCode srch_filter(const Registry *registry, const Args *args, OutBuf *out);
StatusCode srch_leaderboard(const Registry *registry, const Args *args, OutBuf *out);

#endif

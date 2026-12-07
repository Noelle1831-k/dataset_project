#ifndef ALLOC_COMMON_H
#define ALLOC_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_EMP 128
#define MAX_TASK 256
#define MAX_JOURNAL 1024
#define MAX_TOKENS 16
#define MAX_FIELDS 12
#define TOKEN_LEN 64
#define KEY_LEN 32
#define ID_LEN 24
#define NAME_LEN 32

#define SKILL_MIN 0
#define SKILL_MAX 100
#define CAPACITY_MIN 0
#define CAPACITY_MAX 80
#define EFFORT_MIN 1
#define EFFORT_MAX 40
#define PRIORITY_MIN 1
#define PRIORITY_MAX 5
#define PROGRESS_MAX 100

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_UNKNOWN,
    ST_MISSING,
    ST_BAD_ARG,
    ST_RANGE,
    ST_DUPLICATE,
    ST_NOT_FOUND,
    ST_CAPACITY,
    ST_SKILL,
    ST_STATE,
    ST_BUSY
} StatusCode;

typedef enum {
    TASK_OPEN = 0,
    TASK_ACTIVE = 1,
    TASK_COMPLETE = 2
} TaskState;

typedef struct {
    char key[KEY_LEN];
    char value[TOKEN_LEN];
} Field;

typedef struct {
    Field items[MAX_FIELDS];
    int count;
} Fields;

typedef struct {
    char ident[ID_LEN];
    char name[NAME_LEN];
    int64_t skill;
    int64_t capacity;
    int64_t load;
    int64_t tasks;
    bool used;
} Employee;

typedef struct {
    char ident[ID_LEN];
    char title[NAME_LEN];
    char owner[ID_LEN];
    int64_t skill;
    int64_t effort;
    int64_t priority;
    int64_t progress;
    TaskState state;
    bool used;
} Task;

typedef struct {
    Employee emps[MAX_EMP];
    Task tasks[MAX_TASK];
} Registry;

typedef struct {
    int64_t employees;
    int64_t tasks;
    int64_t open;
    int64_t active;
    int64_t complete;
} Counts;

typedef enum {
    JR_ADD_EMP = 0,
    JR_ADD_TASK,
    JR_BIND,
    JR_PROGRESS,
    JR_DEL_EMP,
    JR_DEL_TASK
} JournalKind;

typedef struct {
    JournalKind kind;
    char ident[ID_LEN];
    char task[ID_LEN];
    char emp[ID_LEN];
    char owner[ID_LEN];
    char name[NAME_LEN];
    char title[NAME_LEN];
    int64_t skill;
    int64_t capacity;
    int64_t load;
    int64_t tasks;
    int64_t effort;
    int64_t priority;
    int64_t progress;
    int64_t freed;
    TaskState state;
} Record;

typedef struct {
    Record items[MAX_JOURNAL];
    int count;
} Journal;

/* lexer.c */
const char *lex_status_text(StatusCode status);
const char *lex_get(const Fields *fields, const char *key);
bool lex_has(const Fields *fields, const char *key);
StatusCode lex_tokenize(const char *line, char tokens[][TOKEN_LEN], int *count);
StatusCode lex_parse_fields(char tokens[][TOKEN_LEN], int count, Fields *fields);
StatusCode lex_check_keys(const Fields *fields, const char *const *allowed, int count);
StatusCode lex_int(const Fields *fields, const char *key, int64_t low, int64_t high,
                   int64_t *out);
StatusCode lex_int_opt(const Fields *fields, const char *key, int64_t low, int64_t high,
                       int64_t fallback, int64_t *out);
StatusCode lex_str(const Fields *fields, const char *key, size_t max_len,
                   const char **out);
StatusCode lex_enum(const Fields *fields, const char *key, const char *const *choices,
                    int choice_count, const char *fallback, char *buffer,
                    size_t buffer_size, const char **out);

/* domain.c */
const char *dom_state_name(TaskState state);
Employee dom_make_employee(const char *ident, const char *name, int64_t skill,
                           int64_t capacity);
Task dom_make_task(const char *ident, const char *title, int64_t skill, int64_t effort,
                   int64_t priority);
bool dom_open(const Task *task);
bool dom_active(const Task *task);
bool dom_complete(const Task *task);
StatusCode dom_eligibility(const Employee *employee, const Task *task);
void dom_bind(Employee *employee, Task *task);
void dom_release(Employee *employee, Task *task);
TaskState dom_advance(Task *task, int64_t delta);

/* registry.c */
void reg_init(Registry *reg);
StatusCode reg_add_emp(Registry *reg, const Employee *employee);
StatusCode reg_add_task(Registry *reg, const Task *task);
Employee *reg_get_emp(Registry *reg, const char *ident);
Task *reg_get_task(Registry *reg, const char *ident);
StatusCode reg_require_emp(Registry *reg, const char *ident, Employee **out);
StatusCode reg_require_task(Registry *reg, const char *ident, Task **out);
void reg_drop_emp(Registry *reg, const char *ident);
void reg_drop_task(Registry *reg, const char *ident);
void reg_restore_emp(Registry *reg, const Employee *employee);
void reg_restore_task(Registry *reg, const Task *task);
int reg_emp_rows(Registry *reg, Employee **rows);
int reg_task_rows(Registry *reg, Task **rows);
Counts reg_counts(Registry *reg);
int64_t reg_assigned_effort(Registry *reg);
int64_t reg_total_capacity(Registry *reg);

/* journal.c */
void jrn_init(Journal *journal);
void jrn_record(Journal *journal, Record *record, JournalKind kind);
void jrn_push(Journal *journal, const Record *record);
int jrn_depth(const Journal *journal);
int64_t jrn_rollback(Registry *reg, Journal *journal, int64_t count);

/* ops.c */
StatusCode ops_register(Registry *reg, Journal *journal, const Fields *fields);
StatusCode ops_add_task(Registry *reg, Journal *journal, const Fields *fields);
StatusCode ops_assign(Registry *reg, Journal *journal, const Fields *fields);
StatusCode ops_auto(Registry *reg, Journal *journal, const Fields *fields);
StatusCode ops_progress(Registry *reg, Journal *journal, const Fields *fields);
StatusCode ops_remove(Registry *reg, Journal *journal, const Fields *fields);

/* search.c */
StatusCode srch_filter(Registry *reg, const Fields *fields);

/* metrics.c */
int64_t met_mean_x100(const int64_t *values, int count);
int64_t met_median_x100(int64_t *values, int count);
int64_t met_percentile_x100(int64_t *values, int count, int64_t percent);
int64_t met_outliers(const int64_t *loads, int count);
StatusCode met_report(Registry *reg);

#endif

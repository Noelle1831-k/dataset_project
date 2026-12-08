#ifndef TYCOON_COMMON_H
#define TYCOON_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_ID_LEN 24
#define STAFF_LIMIT 96
#define JOURNAL_LIMIT 512
#define MAX_FIELDS 8
#define MAX_OUT_LINES 32
#define OUT_LINE_SIZE 192
#define MAX_TOKEN_SIZE 48

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_TYPE,
    ST_RANGE,
    ST_UNINIT,
    ST_NOT_FOUND,
    ST_EXISTS,
    ST_LIMIT,
    ST_EMPTY,
    ST_UNKNOWN
} StatusCode;

typedef struct {
    char key[16];
    char value[MAX_TOKEN_SIZE];
} Field;

typedef struct {
    char command[16];
    Field fields[MAX_FIELDS];
    int count;
} LexLine;

typedef enum {
    ROLE_ENG = 0,
    ROLE_SALES,
    ROLE_OPS
} Role;

typedef struct {
    char id[MAX_ID_LEN + 1];
    Role role;
    int64_t skill;
    int64_t salary;
} Employee;

typedef struct {
    int64_t capital;
    int64_t turn;
    bool initialized;
    int64_t total_revenue;
    int64_t total_cost;
    Employee staff[STAFF_LIMIT];
    int staff_count;
} State;

typedef State Snapshot;

typedef struct {
    State *state;
} Registry;

typedef struct {
    Snapshot items[JOURNAL_LIMIT];
    int count;
} Journal;

typedef struct {
    Journal *journal;
} OpsEngine;

typedef struct {
    char lines[MAX_OUT_LINES][OUT_LINE_SIZE];
    int count;
} OutputLines;

const char *status_name(StatusCode status);
StatusCode lex_parse(const char *raw, LexLine *line);
const char *lex_get(const LexLine *line, const char *key);
StatusCode lex_require_fields(const LexLine *line, const char *const *required,
                              int required_count, const char *const *optional,
                              int optional_count);
StatusCode lex_parse_int(const char *text, int64_t low, int64_t high,
                         int64_t *value);
StatusCode lex_parse_id(const char *text, char *out);
StatusCode lex_parse_choice(const char *text, const char *const *choices,
                            int choice_count, char *out, size_t out_size);

void dom_reset(State *state, int64_t capital);
void dom_snapshot(const State *state, Snapshot *snapshot);
void dom_restore(State *state, const Snapshot *snapshot);
StatusCode dom_ensure(const State *state);
StatusCode dom_create_employee(const char *id, const char *role,
                               const char *skill, const char *salary,
                               Employee *employee);
const char *dom_role_name(Role role);
void dom_canonical(const Employee *employee, char *out, size_t out_size);
int64_t dom_validate_capital(const char *text, StatusCode *status);

void reg_init(Registry *registry, State *state);
Employee *reg_find(Registry *registry, const char *id);
bool reg_add(Registry *registry, const Employee *employee);
bool reg_remove(Registry *registry, const char *id, Employee *removed);
int reg_count(const Registry *registry);
int64_t reg_payroll(const Registry *registry);
int reg_role_count(const Registry *registry, const char *role_name);
int reg_collect(const Registry *registry, Employee *out);

void jrn_init(Journal *journal);
StatusCode jrn_record(Journal *journal, const State *state);
StatusCode jrn_rollback(Journal *journal, int64_t steps, Snapshot *restored);
void jrn_clear(Journal *journal);

void ops_init(OpsEngine *engine, Journal *journal);
int64_t ops_capacity(const Employee *employees, int count);
StatusCode ops_hire(State *state, Registry *registry, OpsEngine *engine,
                    const Employee *employee, OutputLines *out);
StatusCode ops_update(State *state, Registry *registry, OpsEngine *engine,
                      const char *id, bool has_skill, int64_t skill,
                      bool has_salary, int64_t salary, OutputLines *out);
StatusCode ops_remove(State *state, Registry *registry, OpsEngine *engine,
                      const char *id, OutputLines *out);
StatusCode ops_step(State *state, Registry *registry, OpsEngine *engine,
                    int64_t demand, int64_t price, int64_t marketing,
                    OutputLines *out);

int srch_filter(const Employee *employees, int count, const char *role,
                Employee *out);
void srch_sort(Employee *employees, int count, const char *sort_key);
int srch_leaderboard(const Employee *employees, int count, const char *role,
                     const char *sort_key, int64_t top, Employee *out);

int64_t met_mean(const int64_t *values, int count);
int64_t met_median(const int64_t *values, int count);
StatusCode met_report(const State *state, Registry *registry, int64_t capacity,
                      const char *role, const char *sort_key, int64_t top,
                      OutputLines *out);

#endif

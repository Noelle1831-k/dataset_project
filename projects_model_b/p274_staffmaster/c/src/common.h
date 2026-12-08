#ifndef STAFFMASTER_COMMON_H
#define STAFFMASTER_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define KEY_MAX 12
#define KEYS_MAX 10
#define VALUE_MAX 240
#define LINE_MAX_LEN 240

typedef enum { ST_OK = 0, ST_SYNTAX, ST_BAD_ARG, ST_RANGE, ST_STATE,
               ST_NOT_FOUND, ST_DUP, ST_CAPACITY, ST_BUDGET, ST_JOURNAL } StatusCode;

typedef struct {
    char command[16];
    int nkeys;
    char keys[KEYS_MAX][KEY_MAX];
    char values[KEYS_MAX][VALUE_MAX];
} Token;

typedef enum { LINE_BLANK, LINE_ERROR, LINE_TOKEN } LineKind;
typedef struct { LineKind kind; Token token; } ParsedLine;

ParsedLine lex_parse(const char *line);
bool lex_int(const char *text, int64_t low, int64_t high, int64_t *out);
bool lex_id(const char *text);
bool lex_task(const char *text);
bool lex_role(const char *text);
const char *lex_get(const Token *token, const char *key);
bool lex_has(const Token *token, const char *key);
bool lex_only_keys(const Token *token, const char *const *allowed, int count);
bool lex_require_keys(const Token *token, const char *const *required, int count);

typedef struct {
    char eid[33];
    char role[16];
    char task[25];
    int64_t skill;
    int64_t salary;
    int64_t load;
    int64_t rating;
    int64_t satisfaction;
    int64_t trained;
    int64_t assignments;
} Employee;

int64_t dom_performance(const Employee *employee);
const char *dom_status(const Employee *employee);
bool dom_build(const char *eid, const char *role, int64_t skill, int64_t salary, Employee *out);
void dom_format(const Employee *employee, char *out, size_t size);

typedef struct EmpNode { Employee emp; struct EmpNode *next; } EmpNode;
typedef struct { EmpNode *head; int count; } Registry;

void reg_init(Registry *registry);
void reg_free(Registry *registry);
bool reg_add(Registry *registry, const Employee *employee);
Employee *reg_get(Registry *registry, const char *eid);
bool reg_contains(const Registry *registry, const char *eid);
int reg_count(const Registry *registry);
int64_t reg_payroll(const Registry *registry);
void reg_clone(const Registry *source, Registry *target);
int reg_risky(const Registry *registry);
int reg_star(const Registry *registry);

typedef struct {
    Registry registry;
    int64_t budget;
    int64_t capacity;
    bool initialized;
} Snapshot;

void snap_free(Snapshot *snapshot);

typedef struct {
    Snapshot *items;
    int len;
    int cap;
} Journal;

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
void jrn_clear(Journal *journal);
void jrn_record(Journal *journal, Snapshot snapshot);
bool jrn_rewind(Journal *journal, int64_t steps, Snapshot *target);

typedef struct {
    Registry registry;
    int64_t budget;
    int64_t capacity;
    bool initialized;
} State;

typedef struct {
    State state;
    Journal journal;
} Engine;

void state_init(State *state);
void state_free(State *state);
bool state_snapshot(const State *state, Snapshot *out);
void state_restore(State *state, Snapshot *snapshot);
void engine_init(Engine *engine);
void engine_free(Engine *engine);

StatusCode ops_init(Engine *engine, int64_t budget, int64_t capacity);
StatusCode ops_hire(Engine *engine, const char *eid, const char *role, int64_t skill, int64_t salary);
StatusCode ops_train(Engine *engine, const char *eid, int64_t points);
StatusCode ops_assign(Engine *engine, const char *eid, const char *task, int64_t load);
StatusCode ops_review(Engine *engine, const char *eid, int64_t rating);
StatusCode ops_rollback(Engine *engine, int64_t steps);

typedef struct {
    bool has_role;
    char role[16];
    bool has_min_skill;
    int64_t min_skill;
    bool has_max_salary;
    int64_t max_salary;
    bool has_max_load;
    int64_t max_load;
    bool has_min_perf;
    int64_t min_perf;
} FilterSpec;

typedef struct { int64_t top; char metric[8]; } LeaderSpec;

bool srch_matches(const Employee *employee, const FilterSpec *spec);
Employee **srch_filter(const Registry *registry, const FilterSpec *spec, int *count);
Employee **srch_leader(const Registry *registry, const LeaderSpec *spec, int *count);
void srch_free(Employee **rows);

int64_t met_median(int64_t *values, int count);
int64_t met_percentile(const int64_t *values, int count, int percent);
StatusCode met_summary(const State *state);
StatusCode met_employee(const Employee *employee);
StatusCode met_filter(Employee **rows, int count);
StatusCode met_leader(Employee **rows, int count, const LeaderSpec *spec);
const char *status_text(StatusCode status);
#endif

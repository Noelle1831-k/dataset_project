#ifndef PROJECT_ALLOCATOR_COMMON_H
#define PROJECT_ALLOCATOR_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define PA_MAX_NAME 16
#define PA_MAX_TOKEN 64
#define PA_MAX_ARGS 16
#define PA_MAX_ROLES 64
#define PA_MAX_TASKS 400
#define PA_MAX_JOURNAL 1000

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef struct {
    int64_t budget;
    int64_t deadline;
    int64_t elapsed;
    int64_t spent;
} Project;

typedef struct {
    char name[PA_MAX_NAME + 1];
    int64_t skill;
    int64_t rate;
    int64_t worked;
} Role;

typedef struct {
    char tid[PA_MAX_NAME + 1];
    char role[PA_MAX_NAME + 1];
    int64_t effort;
    int64_t priority;
    char dep[PA_MAX_NAME + 1];
    int64_t remaining;
    bool done;
    int64_t done_at;
} Task;

typedef struct {
    bool has_project;
    Project project;
    Role roles[PA_MAX_ROLES];
    int role_count;
    Task tasks[PA_MAX_TASKS];
    int task_count;
} State;

typedef struct {
    int64_t total;
    int64_t done;
    int64_t blocked;
    int64_t late;
    int64_t active;
} Counts;

typedef struct {
    char key[PA_MAX_TOKEN];
    char value[PA_MAX_TOKEN];
} Arg;

typedef struct {
    Arg items[PA_MAX_ARGS];
    int count;
} ArgMap;

typedef struct {
    State *snaps;
    int depth;
    int limit;
} Journal;

int lex_tokenize(char *line, char **tokens, int max_tokens);
void lex_command(char **tokens, int count, char *out, size_t out_size);
bool lex_valid_name(const char *text);
bool lex_parse_int(const char *text, int64_t low, int64_t high, int64_t *out);
bool lex_collect_args(char **tokens, int count, const char *const *allowed,
                      int allowed_count, ArgMap *out);
const char *lex_find_arg(const ArgMap *args, const char *key);
bool lex_require(const ArgMap *args, const char *const *keys, int key_count);

Project dom_project(int64_t budget, int64_t deadline);
Role dom_role(const char *name, int64_t skill, int64_t rate);
Task dom_task(const char *tid, const char *role, int64_t effort,
              int64_t priority, const char *dep);
const char *dom_task_status(const State *state, const Task *task);
bool dom_dependency_ready(const State *state, const Task *task);
bool dom_valid_status(const char *value);

void reg_init(State *state);
bool reg_has_project(const State *state);
void reg_reset(State *state, Project project);
Role *reg_role(State *state, const char *name);
Task *reg_task(State *state, const char *tid);
bool reg_add_role(State *state, Role role);
bool reg_add_task(State *state, Task task);
void reg_counts(const State *state, Counts *out);

bool jrn_init(Journal *journal, int limit);
void jrn_free(Journal *journal);
int jrn_depth(const Journal *journal);
bool jrn_capture(Journal *journal, const State *state);
bool jrn_can_restore(const Journal *journal, int64_t steps);
bool jrn_restore(Journal *journal, int64_t steps, State *out);

bool srch_matches(const State *state, const Task *task, const char *status,
                  const char *role, const char *tid, int64_t min_priority,
                  int64_t effort_min, int64_t effort_max);
int srch_filter(const State *state, const char *status, const char *role,
                const char *tid, int64_t min_priority, int64_t effort_min,
                int64_t effort_max, const char *sort_key, Task *out);
int srch_compare(const State *state, const char *sort_key,
                 const Task *left, const Task *right);
void srch_print(const State *state, const Task *task);

int64_t met_mean(const int64_t *values, int count);
int64_t met_median(const int64_t *values, int count);
int64_t met_percentile(const int64_t *values, int count, int64_t percent);
int64_t met_outliers(const int64_t *values, int count);
void met_report(const State *state);

void ops_init(State *state, Journal *journal, char **tokens, int count);
void ops_role(State *state, Journal *journal, char **tokens, int count);
void ops_assign(State *state, Journal *journal, char **tokens, int count);
void ops_advance(State *state, Journal *journal, char **tokens, int count);
void ops_undo(State *state, Journal *journal, char **tokens, int count);
void ops_filter(State *state, Journal *journal, char **tokens, int count);
void ops_report(State *state, Journal *journal, char **tokens, int count);

void route(State *state, Journal *journal, const char *command,
           char **tokens, int count);

#endif

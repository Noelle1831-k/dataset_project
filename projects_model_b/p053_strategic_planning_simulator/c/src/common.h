#ifndef STRATEGIC_COMMON_H
#define STRATEGIC_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define LEX_MAX_ARGS 8
#define LEX_TOKEN_CAP 32
#define PLAN_ID_CAP 16
#define PLAN_SECTOR_CAP 16
#define SCENARIO_NAME_CAP 20

typedef enum {
    ST_OK = 0, ST_EMPTY, ST_BAD_ARG, ST_SYNTAX, ST_RANGE, ST_UNKNOWN,
    ST_STATE, ST_CONFLICT, ST_NOT_FOUND, ST_BUDGET, ST_UNDO
} StatusCode;

typedef struct {
    char key[16];
    char value[LEX_TOKEN_CAP];
} KeyValue;

typedef struct {
    KeyValue items[LEX_MAX_ARGS];
    int count;
} ArgList;

typedef struct {
    char pid[PLAN_ID_CAP];
    char sector[PLAN_SECTOR_CAP];
    int64_t priority;
    int64_t cost;
    int64_t progress;
    int64_t spent;
} Plan;

typedef struct {
    Plan *items;
    size_t count;
    size_t cap;
} Registry;

typedef struct {
    char pid[PLAN_ID_CAP];
    int64_t progress_before;
    int64_t spent_before;
    int64_t budget_before;
    int64_t turn_before;
    int64_t amount;
} Transaction;

typedef struct {
    Transaction *items;
    size_t count;
    size_t cap;
} Journal;

typedef struct {
    bool initialized;
    char name[SCENARIO_NAME_CAP];
    int64_t budget;
    int64_t target;
    int64_t turn;
    Registry registry;
    Journal journal;
} Scenario;

StatusCode lex_parse_line(const char *raw, char *command, size_t command_cap,
                          char tokens[][LEX_TOKEN_CAP], int *token_count);
StatusCode lex_decode_int(const char *text, int64_t low, int64_t high, int64_t *out);
StatusCode lex_parse_args(char tokens[][LEX_TOKEN_CAP], int token_count,
                          const char *const *allowed, int allowed_count, ArgList *out);
const char *lex_get(const ArgList *args, const char *key);
bool lex_has(const ArgList *args, const char *key);
bool lex_required(const ArgList *args, const char *const *keys, int key_count);
const char *lex_status_code(StatusCode status);

bool dom_valid_token(const char *text, size_t limit);
bool dom_valid_sector(const char *sector);
const char *dom_plan_status(const Plan *plan);
int64_t dom_ratio_bp(const Plan *plan);
int64_t dom_score_plan(const Plan *plan);
char dom_grade_for(int64_t score);
int64_t dom_effective_gain(int64_t amount, const char *sector);

void reg_init(Registry *reg);
void reg_free(Registry *reg);
StatusCode reg_add(Registry *reg, const Plan *plan);
Plan *reg_get(Registry *reg, const char *pid);
size_t reg_count(const Registry *reg);
size_t reg_completed_count(const Registry *reg);
int64_t reg_total_spent(const Registry *reg);
Plan **reg_ordered(Registry *reg, size_t *count);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
StatusCode jrn_record(Journal *journal, const Transaction *transaction);
size_t jrn_depth(const Journal *journal);
StatusCode jrn_pop(Journal *journal, Transaction *out);

void ops_init_engine(Scenario *scenario);
void ops_free_engine(Scenario *scenario);
StatusCode ops_init(Scenario *scenario, const char *name, int64_t budget, int64_t target,
                    char *out, size_t cap);
StatusCode ops_register(Scenario *scenario, const char *pid, const char *sector,
                        int64_t priority, int64_t cost, char *out, size_t cap);
StatusCode ops_act(Scenario *scenario, const char *pid, int64_t amount, char *out, size_t cap);
StatusCode ops_undo(Scenario *scenario, int64_t steps, char *out, size_t cap);

size_t srch_filter(Plan *const *plans, size_t count, const char *sector,
                   int64_t minimum, Plan **out);
void srch_sort(Plan **plans, size_t count, const char *mode);

int64_t met_median(int64_t *values, size_t count);
int64_t met_percentile(int64_t *values, size_t count, int64_t percent);
void met_rollup(Plan *const *plans, size_t count, int64_t *mean, int64_t *median, int64_t *p90);
int met_render_score(const Plan *plan, char *out, size_t cap);
int met_render_state(const Plan *plan, char *out, size_t cap);

#endif

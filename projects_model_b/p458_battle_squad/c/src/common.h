#ifndef BATTLE_SQUAD_COMMON_H
#define BATTLE_SQUAD_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_UNITS 512
#define MAX_FRAMES 96
#define MAX_TOKENS 9
#define MAX_TOKEN 96
#define MAX_FIELDS 8
#define MAX_KEY 16
#define MAX_VALUE 64
#define MAX_ID 17
#define MAX_NAME 25

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_UNKNOWN,
    ST_MISSING,
    ST_VALUE,
    ST_DUPLICATE,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_FULL,
    ST_HISTORY
} StatusCode;

typedef struct {
    char items[MAX_TOKENS][MAX_TOKEN];
    int count;
} Tokens;

typedef struct {
    char keys[MAX_FIELDS][MAX_KEY];
    char vals[MAX_FIELDS][MAX_VALUE];
    int count;
} Fields;

typedef struct {
    char id[MAX_ID];
    char name[MAX_NAME];
    int role;
    int64_t power;
    int64_t stamina;
    int64_t cost;
    int active;
} Unit;

typedef struct {
    Unit units[MAX_UNITS];
    int count;
} Registry;

typedef struct {
    int64_t wins;
    int64_t losses;
    int64_t total_score;
    int64_t best_score;
    int64_t last_wave;
} Battle;

typedef struct {
    Unit *units;
    int count;
    Battle battle;
} Frame;

typedef struct {
    Frame *frames;
    int count;
} Journal;

typedef struct {
    Registry registry;
    Battle battle;
    Journal *journal;
    int64_t tick;
} OperationEngine;

typedef struct {
    int has_role;
    int role;
    int has_active;
    int active;
    int64_t min_power;
    int64_t max_power;
    char sort[8];
    char order[5];
    int limit;
} RosterQuery;

const char *st_tag(StatusCode status);

StatusCode lex_tokenize(const char *line, Tokens *out);
StatusCode lex_parse_fields(const Tokens *tokens, int start, Fields *out);
bool lex_has(const Fields *fields, const char *key);
const char *lex_get(const Fields *fields, const char *key);
StatusCode lex_require_keys(const Fields *fields, const char *allowed[], int allowed_count);
StatusCode lex_int(const Fields *fields, const char *key, int64_t low, int64_t high,
                   int required, int64_t *out, int *present);
StatusCode lex_text(const Fields *fields, const char *key, size_t limit,
                    char *out, size_t capacity);
StatusCode lex_id(const Fields *fields, char *out, size_t capacity);
StatusCode lex_role(const Fields *fields, int *out);
void lex_upper(char *text);

int dom_role_from_text(const char *text);
const char *dom_role_name(int role);
void dom_build(Unit *out, const char *id, const char *name, int role,
               int64_t power, int64_t stamina, int64_t cost);
int64_t dom_adjusted_power(const Unit *unit);
void dom_with_stats(Unit *unit, int has_power, int64_t power,
                    int has_stamina, int64_t stamina, int has_cost, int64_t cost);
void dom_line(const Unit *unit, char *out, size_t capacity);

int reg_find_index(const Registry *reg, const char *id);
const Unit *reg_find(const Registry *reg, const char *id);
StatusCode reg_add(Registry *reg, const Unit *unit);
bool reg_remove(Registry *reg, const char *id, Unit *removed);
StatusCode reg_update(Registry *reg, const char *id, int has_power, int64_t power,
                      int has_stamina, int64_t stamina, int has_cost, int64_t cost,
                      Unit *changed);
int reg_count(const Registry *reg);
int reg_active_count(const Registry *reg);
int64_t reg_total_power(const Registry *reg);

StatusCode jrn_init(Journal *journal, const Unit *units, int count, const Battle *battle);
StatusCode jrn_commit(Journal *journal, const Unit *units, int count, const Battle *battle);
StatusCode jrn_rollback(Journal *journal, int steps, Unit *out_units, int *out_count,
                        Battle *out_battle);
void jrn_free(Journal *journal);

StatusCode ops_init(OperationEngine *engine);
void ops_destroy(OperationEngine *engine);
StatusCode ops_recruit(OperationEngine *engine, const Fields *fields);
StatusCode ops_update(OperationEngine *engine, const Fields *fields);
StatusCode ops_remove(OperationEngine *engine, const Fields *fields);
StatusCode ops_drill(OperationEngine *engine, const Fields *fields);
StatusCode ops_rollback(OperationEngine *engine, const Fields *fields);

StatusCode srch_parse(const Fields *fields, RosterQuery *query);
StatusCode srch_run_roster(const Registry *reg, const Fields *fields);

int64_t met_mean(const int64_t *values, int count);
int64_t met_median(const int64_t *values, int count);
int64_t met_percentile(const int64_t *values, int count, int percent);
int met_outliers(const int64_t *values, int count);
int64_t met_winrate_bp(int64_t wins, int64_t losses);
void met_render_stats(const Registry *reg, const Battle *battle);

StatusCode dispatch(OperationEngine *engine, const char *command, const Fields *fields);
int main(void);

#endif

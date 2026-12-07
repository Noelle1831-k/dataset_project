#ifndef KINGDOM_COMMON_H
#define KINGDOM_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define REG_CAP 128
#define JRN_LIMIT 48
#define MAX_PARAMS 16
#define MAX_RESOURCE 2000000LL
#define MAX_POP 1000000LL

typedef enum {
    ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY, ST_SYNTAX,
    ST_DUPLICATE, ST_INSUFFICIENT, ST_LIMIT, ST_ROLLBACK_RANGE
} StatusCode;

typedef struct {
    char key[17];
    char value[33];
} Param;

typedef struct {
    char verb[17];
    Param params[MAX_PARAMS];
    int pcount;
} Command;

typedef struct {
    char kid[17];
    char name[21];
    int64_t gold;
    int64_t food;
    int64_t troops;
    int64_t pop;
    int64_t stability;
    int64_t farm;
    int64_t barracks;
    int64_t market;
    int64_t wall;
} Kingdom;

typedef struct {
    Kingdom items[REG_CAP];
    int count;
    int8_t relations[REG_CAP][REG_CAP];
} Registry;

typedef struct {
    Registry state;
    int64_t turns;
} Snapshot;

typedef struct {
    Snapshot *snaps;
    int start;
    int count;
    int limit;
} Journal;

typedef struct {
    StatusCode status;
    char lines[64][256];
    int count;
} Result;

const char *st_error(StatusCode status);
void result_ok(Result *result);
void result_fail(Result *result, StatusCode status);
void result_add(Result *result, const char *line);

StatusCode lex_tokenize(const char *line, Command *command);
StatusCode lex_parse_uint(const char *text, int64_t *value);
bool lex_valid_atom(const char *text, size_t limit);
StatusCode lex_check_keys(const Command *command, const char *const required[], int nreq,
                          const char *const optional[], int nopt);
const char *lex_get(const Command *command, const char *key);

int64_t dom_clamp(int64_t value, int64_t low, int64_t high);
int64_t dom_power(const Kingdom *kingdom);
Kingdom dom_make_kingdom(const char *kid, const char *name,
                         int64_t gold, int64_t food, int64_t troops, int64_t pop);

StatusCode reg_add(Registry *registry, const Kingdom *kingdom);
Kingdom *reg_get(Registry *registry, const char *kid);
const Kingdom *reg_get_const(const Registry *registry, const char *kid);
int reg_index(const Registry *registry, const char *kid);
void reg_relation_set(Registry *registry, const char *left, const char *right,
                      const char *stance);
const char *reg_relation_get(const Registry *registry, const char *left, const char *right);
void reg_relation_counts(const Registry *registry, const char *kid, int *allies, int *wars);
void reg_pair_counts(const Registry *registry, int *allies, int *wars);
void reg_snapshot(const Registry *registry, Snapshot *snapshot);
void reg_restore(Registry *registry, const Snapshot *snapshot);

void jrn_init(Journal *journal, int limit);
void jrn_free(Journal *journal);
void jrn_capture(Journal *journal, const Registry *registry, int64_t turns);
StatusCode jrn_rollback(Journal *journal, Registry *registry, int64_t steps, int64_t *turns);

StatusCode ops_register(Registry *registry, Journal *journal, int64_t *turns,
                        const Command *command, Result *result);
StatusCode ops_build(Registry *registry, Journal *journal, int64_t *turns,
                     const Command *command, Result *result);
StatusCode ops_act(Registry *registry, Journal *journal, int64_t *turns,
                   const Command *command, Result *result);
StatusCode ops_step(Registry *registry, Journal *journal, int64_t *turns,
                    const Command *command, Result *result);
StatusCode ops_diplomacy(Registry *registry, Journal *journal, int64_t *turns,
                         const Command *command, Result *result);
StatusCode ops_rollback(Registry *registry, Journal *journal, int64_t *turns,
                        const Command *command, Result *result);

StatusCode srch_filter(const Registry *registry, const Command *command, Result *result);
StatusCode srch_leaderboard(const Registry *registry, const Command *command, Result *result);
StatusCode srch_report(const Registry *registry, const Command *command, Result *result);
const char *srch_format_row(const Kingdom *kingdom, char *buffer, size_t size);

StatusCode met_rollup(const Registry *registry, Result *result);
StatusCode met_state(const Registry *registry, int64_t turns, Result *result);
#endif

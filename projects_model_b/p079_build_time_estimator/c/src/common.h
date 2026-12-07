#ifndef BUILD_ESTIMATOR_COMMON_H
#define BUILD_ESTIMATOR_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_PROJECTS 256
#define MAX_JOURNAL 900
#define MAX_TOKENS 16
#define MAX_FIELDS 16
#define ID_CAP 33

typedef enum {
    ST_OK = 0,
    ST_BAD_SYNTAX,
    ST_UNKNOWN_CMD,
    ST_INVALID_ID,
    ST_BAD_FIELD,
    ST_DUP_FIELD,
    ST_MISSING_FIELD,
    ST_BAD_VALUE,
    ST_EXISTS,
    ST_NOT_FOUND,
    ST_BAD_ARG,
    ST_NO_HISTORY,
    ST_UNDERFLOW,
    ST_FULL
} StatusCode;

typedef struct {
    char keys[MAX_FIELDS][32];
    char vals[MAX_FIELDS][64];
    int count;
} LexFields;

typedef struct {
    char ident[ID_CAP];
    int64_t modules;
    int64_t loc;
    int64_t complexity;
    int64_t team;
} DomProject;

typedef struct {
    int64_t compile;
    int64_t link;
    int64_t coordination;
    int64_t total;
} DomEstimate;

typedef struct {
    DomProject items[MAX_PROJECTS];
    int count;
    int mutation_count;
} Registry;

typedef struct {
    char operation[16];
    char ident[ID_CAP];
    Registry state;
} JournalEntry;

typedef struct {
    JournalEntry *entries;
    int count;
    int capacity;
} JournalLog;

typedef struct {
    Registry *reg;
    JournalLog *journal;
} OpsEngine;

typedef struct {
    int64_t count;
    int64_t total;
    int64_t mean;
    int64_t median;
    int64_t p90;
    int64_t slow;
} ReportStats;

const char *st_text(StatusCode status);

StatusCode lex_split(char *line, char **tokens, int cap, int *count);
StatusCode lex_decode_id(const char *raw, char out[ID_CAP]);
StatusCode lex_decode_uint(const char *raw, int64_t *value);
StatusCode lex_decode_assignments(char **tokens, int count, LexFields *fields);
StatusCode lex_validate_build(LexFields *fields, bool require_all);
StatusCode lex_validate_filter(LexFields *fields);
const char *lex_get(const LexFields *fields, const char *key);

StatusCode dom_build(const char *ident, const LexFields *fields, DomProject *out);
StatusCode dom_apply(DomProject *project, const LexFields *fields);
StatusCode dom_check(const DomProject *project);
DomEstimate dom_estimate(const DomProject *project);
const char *dom_status_for(int64_t total);

void reg_init(Registry *reg);
DomProject *reg_find(Registry *reg, const char *ident);
const DomProject *reg_find_const(const Registry *reg, const char *ident);
StatusCode reg_add(Registry *reg, const DomProject *project);
StatusCode reg_put(Registry *reg, const DomProject *project);
StatusCode reg_remove(Registry *reg, const char *ident);
int64_t reg_total(const Registry *reg);
void reg_restore(Registry *reg, const Registry *snapshot);

StatusCode jrn_init(JournalLog *journal);
void jrn_destroy(JournalLog *journal);
StatusCode jrn_record(JournalLog *journal, const char *operation,
                      const char *ident, const Registry *state);
StatusCode jrn_revert(JournalLog *journal, int steps,
                      Registry *target, StatusCode *error);

void ops_init(OpsEngine *engine, Registry *reg, JournalLog *journal);
StatusCode ops_register(OpsEngine *engine, char **args, int count);
StatusCode ops_update(OpsEngine *engine, char **args, int count);
StatusCode ops_remove(OpsEngine *engine, char **args, int count);
StatusCode ops_rollback(OpsEngine *engine, char **args, int count);
StatusCode ops_filter(OpsEngine *engine, char **args, int count);
StatusCode ops_leaderboard(OpsEngine *engine, char **args, int count);
StatusCode ops_report(OpsEngine *engine, char **args, int count);

StatusCode srch_filter(const Registry *reg, const LexFields *filters);
StatusCode srch_leaderboard(const Registry *reg, int64_t limit);

ReportStats met_calculate(const Registry *reg);
StatusCode met_report(const Registry *reg);

#endif

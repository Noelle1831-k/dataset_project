#ifndef CULTURE_COMMON_H
#define CULTURE_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_REG 300
#define MAX_JOURNAL 256
#define MAX_ARGS 32
#define MAX_TOKEN 80

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY, ST_DUP,
               ST_RANGE, ST_TYPE, ST_SYNTAX, ST_CMD, ST_STATE } StatusCode;

typedef enum { STATE_ACTIVE = 0, STATE_ARCHIVED = 1 } RecordState;

typedef struct {
    char key[24];
    char value[MAX_TOKEN];
} Pair;

typedef struct {
    int count;
    Pair pairs[MAX_ARGS];
} Args;

typedef struct {
    char id[25];
    char title[33];
    char kind[9];
    char region[17];
    int64_t duration;
    int64_t score;
    int archived;
} Expression;

typedef struct {
    Expression items[MAX_REG];
    int count;
} Registry;

typedef struct {
    Expression *items;
    int count;
} Snapshot;

typedef struct {
    Snapshot frames[MAX_JOURNAL];
    int depth;
} Journal;

StatusCode lex_parse(const char *line, char command[16], Args *args);
const Pair *lex_get(const Args *args, const char *key);
bool lex_unknown(const Args *args, const char *const *allowed, int count);
StatusCode lex_int(const Args *args, const char *key, int64_t lo, int64_t hi,
                   bool required, int64_t fallback, int64_t *out);
StatusCode lex_text(const Args *args, const char *key, size_t limit,
                    bool required, const char *fallback, char *out);
const char *lex_code(StatusCode code);

StatusCode dom_build(const Args *args, Expression *expr);
StatusCode dom_mutate(Expression *expr, const Args *args);
const char *dom_status(const Expression *expr);
void dom_line(const Expression *expr, char out[160]);

void reg_init(Registry *reg);
int reg_size(const Registry *reg);
Expression *reg_find(Registry *reg, const char *id);
const Expression *reg_find_const(const Registry *reg, const char *id);
bool reg_contains(const Registry *reg, const char *id);
bool reg_add(Registry *reg, const Expression *expr);
bool reg_replace(Registry *reg, const Expression *expr);
bool reg_remove(Registry *reg, const char *id);
Expression *reg_snapshot(const Registry *reg, int *count);
void reg_restore(Registry *reg, const Expression *items, int count);
int reg_ordered(const Registry *reg, Expression *out);

void jrn_init(Journal *journal);
int jrn_depth(const Journal *journal);
bool jrn_empty(const Journal *journal);
int jrn_checkpoint(const Journal *journal);
void jrn_record(Journal *journal, const Registry *reg);
int jrn_rollback(Journal *journal, Registry *reg, int count);

void ops_register(Registry *reg, Journal *journal, const Args *args);
void ops_update(Registry *reg, Journal *journal, const Args *args);
void ops_remove(Registry *reg, Journal *journal, const Args *args);
void ops_rollback(Registry *reg, Journal *journal, const Args *args);

void srch_filter(const Registry *reg, const Args *args);
void srch_leaderboard(const Registry *reg, const Args *args);

void met_report(const Registry *reg, const Args *args);

#endif

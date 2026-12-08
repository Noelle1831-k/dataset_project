#ifndef SPACE_COMMON_H
#define SPACE_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_ID 16
#define MAX_PLANETS 200
#define MAX_SNAPSHOTS 700
#define MAX_TOKENS 12
#define LINE_SIZE 512

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_SYNTAX,
    ST_RANGE,
    ST_EXISTS,
    ST_CAPACITY,
    ST_HISTORY
} StatusCode;

typedef enum {
    KIND_ROCKY = 0,
    KIND_GAS,
    KIND_ICE
} PlanetKind;

typedef enum {
    FLD_RESOURCE = 0,
    FLD_DANGER,
    FLD_CIV,
    FLD_FLEET,
    FLD_TECH,
    FLD_SCORE
} FieldId;

typedef enum {
    OP_LT = 0,
    OP_LE,
    OP_GT,
    OP_GE,
    OP_EQ
} CompareOp;

typedef struct {
    char id[MAX_ID];
    PlanetKind kind;
    int resource;
    int danger;
    int civ;
    int fleet;
    int tech;
} Planet;

typedef struct {
    Planet items[MAX_PLANETS];
    int count;
    int capacity;
} Registry;

typedef struct {
    Planet items[MAX_SNAPSHOTS][MAX_PLANETS];
    int counts[MAX_SNAPSHOTS];
    int count;
} Journal;

typedef struct {
    bool ok;
    int value;
    StatusCode error;
} ParsedInt;

int lex_tokenize(char *line, char **tokens, int max_tokens);
ParsedInt lex_parse_int(const char *token, int low, int high);
bool lex_parse_id(const char *token);
bool lex_parse_kind(const char *token, PlanetKind *kind);
bool lex_parse_field(const char *token, FieldId *field);
bool lex_parse_op(const char *token, CompareOp *op);
const char *lex_error_text(StatusCode status);

Planet dom_make_planet(const char *id, PlanetKind kind, int resource,
                       int danger, int civ);
int dom_score(const Planet *planet);
const char *dom_status(const Planet *planet);
int dom_field_value(const Planet *planet, FieldId field);
void dom_bounds(FieldId field, int *low, int *high);
bool dom_assign(Planet *planet, FieldId field, int value);
bool dom_upgrade(const Planet *planet, FieldId field, int amount, int *proposed);

void reg_init(Registry *reg);
bool reg_add(Registry *reg, const Planet *planet);
bool reg_remove(Registry *reg, const char *id);
Planet *reg_find(Registry *reg, const char *id);
int reg_count(const Registry *reg);
int reg_sorted(const Registry *reg, const Planet **rows, int max_rows);
int reg_status_count(const Registry *reg, const char *status);

void jrn_init(Journal *journal, const Registry *reg);
void jrn_record(Journal *journal, const Registry *reg);
int jrn_rollback(Journal *journal, Registry *reg, int steps);
int jrn_depth(const Journal *journal);

int srch_filter(const Registry *reg, FieldId field, CompareOp op, int value,
                const Planet **rows, int max_rows);
int srch_leaderboard(const Registry *reg, FieldId field, int limit,
                     const Planet **rows, int max_rows);
void srch_metric_span(const Registry *reg, FieldId field, int *low, int *high);

int met_mean(const int *values, int count);
int met_median(const int *values, int count);
int met_percentile(const int *values, int count, int percent);
void met_report(const Registry *reg, char *out, size_t cap);

StatusCode ops_register(Registry *reg, Journal *journal, int argc,
                        char **argv, char *out, size_t cap);
StatusCode ops_upgrade(Registry *reg, Journal *journal, int argc,
                       char **argv, char *out, size_t cap);
StatusCode ops_remove(Registry *reg, Journal *journal, int argc,
                      char **argv, char *out, size_t cap);
StatusCode ops_rollback(Registry *reg, Journal *journal, int argc,
                        char **argv, char *out, size_t cap);

#endif

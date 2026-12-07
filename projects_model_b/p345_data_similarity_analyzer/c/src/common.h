#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define TOKEN_MAX 16
#define MAX_TOKENS 24
#define REG_MAX_ITEMS 40
#define JRN_MAX_SNAPSHOTS 1024
#define SCALE 10000

typedef long long i64;

typedef enum {
    ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EXISTS, ST_RANGE, ST_UNKNOWN
} StatusCode;

typedef struct {
    char name[TOKEN_MAX + 1];
    int count;
    char tokens[MAX_TOKENS][TOKEN_MAX + 1];
} Dataset;

typedef struct {
    int count;
    char action[32];
    Dataset items[REG_MAX_ITEMS];
} State;

typedef struct {
    int count;
    Dataset items[REG_MAX_ITEMS];
} Registry;

typedef struct {
    State *states;
    int size;
    int capacity;
} Journal;

typedef struct {
    StatusCode status;
    char text[192];
} OpResult;

typedef struct {
    Registry reg;
    Journal jrn;
} OperationEngine;

typedef struct {
    char name[TOKEN_MAX + 1];
    i64 score;
} ScoreRow;

typedef struct {
    char name[TOKEN_MAX + 1];
    i64 scores[REG_MAX_ITEMS];
} MatrixRow;

typedef struct {
    int count;
    i64 mean;
    i64 median;
    i64 p90;
    int outliers;
} Summary;

int lex_split(char *line, char **parts, int capacity);
int lex_parse_uint(const char *text, i64 low, i64 high, i64 *value);
bool lex_valid_name(const char *text, int limit);
void lex_command(const char *text, char *out, int capacity);
bool lex_metric(const char *text, char *out, int capacity);
const char *dom_status_text(StatusCode status);
bool dom_build_dataset(const char *name, char **raw, int raw_count, Dataset *out);
i64 dom_intersection(const Dataset *left, const Dataset *right);
void dom_token_csv(const Dataset *dataset, char *out, int capacity);
int dom_size(const Dataset *dataset);
i64 met_jaccard(const Dataset *left, const Dataset *right);
i64 met_cosine(const Dataset *left, const Dataset *right);
i64 met_similarity(const Dataset *left, const Dataset *right, const char *metric);
Summary met_summarize(const i64 *scores, int count);
void reg_init(Registry *reg);
int reg_find(const Registry *reg, const char *name);
bool reg_add(Registry *reg, const Dataset *dataset);
bool reg_update(Registry *reg, const Dataset *dataset);
bool reg_remove(Registry *reg, const char *name);
int reg_count(const Registry *reg);
void reg_export(const Registry *reg, State *state);
void reg_restore(Registry *reg, const State *state);
int reg_sorted_indices(const Registry *reg, int *indices, int capacity);
void jrn_init(Journal *jrn);
int jrn_record(Journal *jrn, const char *action, const State *state);
int jrn_version(const Journal *jrn);
StatusCode jrn_rollback(Journal *jrn, int steps, State **restored, int *version);
void ops_init(OperationEngine *engine);
OpResult ops_register(OperationEngine *engine, const char *name, char **raw, int raw_count);
OpResult ops_update(OperationEngine *engine, const char *name, char **raw, int raw_count);
OpResult ops_remove(OperationEngine *engine, const char *name);
OpResult ops_rollback(OperationEngine *engine, int steps);
StatusCode srch_compare(const Registry *reg, const char *left, const char *right,
                        const char *metric, i64 *score);
int srch_ranked(const Registry *reg, const char *target, const char *metric,
                i64 low, i64 high, int limit, ScoreRow *rows, int capacity);
int srch_matrix(const Registry *reg, const char *metric, char ids[][TOKEN_MAX + 1],
                MatrixRow *rows, int capacity);

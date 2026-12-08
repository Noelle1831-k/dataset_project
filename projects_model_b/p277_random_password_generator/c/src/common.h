#ifndef PASSWORD_ENGINE_COMMON_H
#define PASSWORD_ENGINE_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>
#include <stdarg.h>
#include <errno.h>

#define MAX_ID_LEN 32
#define MAX_PASSWORD_LEN 128
#define MAX_RECIPES 512
#define MAX_JOURNAL 2048
#define MAX_KEYS 12
#define MAX_KEY_LEN 16
#define MAX_VALUE_LEN 48
#define MAX_LINE_LEN 1024
#define MAX_OUT_LINES 600
#define OUT_LINE_LEN 512
#define MAX_POOLS 4
#define POOL_BUF 64

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_SYNTAX,
    ST_RANGE,
    ST_NOT_FOUND,
    ST_DUPLICATE,
    ST_ROLLBACK,
    ST_EMPTY,
    ST_CMD,
    ST_STATE
} StatusCode;

const char *st_code(StatusCode status);

typedef struct {
    char key[MAX_KEY_LEN];
    char value[MAX_VALUE_LEN];
} KeyValue;

typedef struct {
    char verb[16];
    KeyValue pairs[MAX_KEYS];
    int count;
} ParsedLine;

typedef struct {
    char rid[MAX_ID_LEN + 1];
    int length;
    int upper;
    int lower;
    int digits;
    int symbols;
    int ambiguous;
    int64_t seed;
    int version;
    bool generated;
    char password[MAX_PASSWORD_LEN + 1];
    int score;
    int entropy;
} Recipe;

typedef struct {
    Recipe items[MAX_RECIPES];
    int count;
} RecipeList;

typedef struct {
    char lines[MAX_OUT_LINES][OUT_LINE_LEN];
    int count;
} Output;

typedef struct {
    Recipe items[MAX_RECIPES];
    int count;
    int revision;
} Registry;

typedef struct {
    char kind[16];
    char rid[MAX_ID_LEN + 1];
    bool has_before;
    Recipe before;
    int revision_before;
} JournalEntry;

typedef struct {
    JournalEntry entries[MAX_JOURNAL];
    int count;
} JournalLog;

typedef struct {
    Registry *reg;
    JournalLog *log;
} OpsEngine;

StatusCode lex_parse_line(const char *line, ParsedLine *parsed);
const char *lex_value(const ParsedLine *parsed, const char *key);
StatusCode lex_parse_int(const ParsedLine *parsed, const char *key,
                         int low, int high, bool required, int64_t fallback,
                         int64_t *out);
StatusCode lex_parse_bool(const ParsedLine *parsed, const char *key,
                          bool required, int fallback, int *out);
StatusCode lex_parse_id(const ParsedLine *parsed, const char *key,
                        bool required, char out[MAX_ID_LEN + 1]);
StatusCode lex_reject_unknown(const ParsedLine *parsed,
                              const char *const allowed[], int allowed_count);

int dom_class_count(const Recipe *recipe);
void dom_clean_alphabet(const char *text, int ambiguous, char *out, size_t cap);
int dom_fill_pools(const Recipe *recipe, char storage[][POOL_BUF],
                   const char *pools[MAX_POOLS]);
int dom_pool_size(const Recipe *recipe);
int dom_ilog2(int value);
int dom_signed_score(const Recipe *recipe);
void dom_invalidate(Recipe *recipe);
void dom_copy(Recipe *dst, const Recipe *src);
void dom_validate_policy(int length, int upper, int lower, int digits,
                         int symbols, StatusCode *status);
StatusCode dom_build_recipe(const ParsedLine *parsed, Recipe *out);

void reg_init(Registry *registry);
int reg_find(const Registry *registry, const char *rid);
Recipe *reg_get(Registry *registry, const char *rid);
const Recipe *reg_get_const(const Registry *registry, const char *rid);
StatusCode reg_add(Registry *registry, const Recipe *recipe);
void reg_put(Registry *registry, const Recipe *recipe);
bool reg_remove(Registry *registry, const char *rid);
void reg_remove_any(Registry *registry, const char *rid);
int reg_size(const Registry *registry);
int reg_generated_count(const Registry *registry);
int reg_total_version(const Registry *registry);
void reg_all(const Registry *registry, RecipeList *out);

void jrn_init(JournalLog *log);
StatusCode jrn_record(JournalLog *log, const char *kind, const char *rid,
                      const Recipe *before, int revision_before);
int jrn_depth(const JournalLog *log);
bool jrn_can_rollback(const JournalLog *log, int steps);
JournalEntry *jrn_pop(JournalLog *log);
const char *jrn_peek_kind(const JournalLog *log);
void jrn_clear(JournalLog *log);

void ops_init(OpsEngine *engine, Registry *registry, JournalLog *log);
StatusCode ops_create(OpsEngine *engine, const ParsedLine *parsed,
                      Output *out);
StatusCode ops_update(OpsEngine *engine, const ParsedLine *parsed,
                      Output *out);
StatusCode ops_remove(OpsEngine *engine, const ParsedLine *parsed,
                      Output *out);
StatusCode ops_generate(OpsEngine *engine, const ParsedLine *parsed,
                        Output *out);
StatusCode ops_rollback(OpsEngine *engine, const ParsedLine *parsed,
                        Output *out);
int ops_materialize(const Recipe *recipe, char *out, size_t cap);

StatusCode srch_filter(const Registry *registry, const ParsedLine *parsed,
                       RecipeList *matches);
StatusCode srch_rank(const Registry *registry, int limit, RecipeList *ordered);
void srch_scan_ids(const Registry *registry, const char *prefix,
                   char ids[][MAX_ID_LEN + 1], int *count);

int met_mean_length(const RecipeList *recipes);
int met_median_length(const RecipeList *recipes);
int met_max_score(const RecipeList *recipes);
int met_outlier_count(const RecipeList *recipes);
void met_render_filter(const RecipeList *recipes, Output *out);
void met_render_rank(const RecipeList *ordered, int total, Output *out);

void out_init(Output *out);
StatusCode out_add(Output *out, const char *format, ...);
StatusCode out_vadd(Output *out, const char *format, va_list args);

bool app_dispatch(const char *line, OpsEngine *engine, Output *out,
                  StatusCode *status);
int app_run(FILE *input);

#endif

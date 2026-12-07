#ifndef ENGINE_COMMON_H
#define ENGINE_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_STRUCTURES 48
#define MAX_LEVEL 9
#define MAX_ID_LEN 16
#define MAX_TOKEN_LEN 64
#define MAX_TOKENS 12
#define MAX_FIELDS 8
#define MAX_LINE 320
#define MAX_RESULT_LINES 420
#define JOURNAL_LIMIT 4096
#define RES_CAP 1000000000LL

typedef enum {
  ST_OK = 0,
  ST_BAD_ARG,
  ST_NOT_FOUND,
  ST_EMPTY,
  ST_RANGE,
  ST_SYNTAX,
  ST_TYPE,
  ST_ALREADY,
  ST_INSUFFICIENT,
  ST_NOT_INIT,
  ST_INTERNAL
} StatusCode;

typedef struct {
  int64_t food;
  int64_t wood;
  int64_t stone;
  int64_t gold;
} Resources;

typedef struct {
  char id[MAX_ID_LEN + 4];
  char type[16];
  int level;
} Structure;

typedef struct {
  int64_t turn;
  int era;
  Resources res;
  int64_t happiness;
} State;

typedef struct {
  char key[24];
  char value[48];
} Field;

typedef struct {
  char verb[12];
  Field fields[MAX_FIELDS];
  int nfields;
} ParsedLine;

typedef struct {
  Structure items[MAX_STRUCTURES];
  int count;
} Registry;

typedef struct {
  char label[40];
  State state;
  Structure items[MAX_STRUCTURES];
  int n_items;
} Snapshot;

typedef struct {
  Snapshot *entries;
  size_t count;
  size_t cap;
} Journal;

typedef struct {
  State *state;
  Registry *registry;
} OpsContext;

typedef struct {
  int count;
  int64_t sum;
  int64_t mean;
  int64_t median;
  int64_t min;
  int64_t max;
  int64_t p95;
} Metrics;

typedef struct {
  char lines[MAX_RESULT_LINES][MAX_LINE];
  int nlines;
  bool stop;
} CmdResult;

/* lexer */
StatusCode lex_tokenize(const char *line, char (*tokens)[MAX_TOKEN_LEN], int *count);
StatusCode lex_parse_int(const char *text, int64_t lo, int64_t hi, int64_t *out);
StatusCode lex_parse_ident(const char *text, char *out, size_t cap);
StatusCode lex_parse_line(const char *line, const char *const *allowed, int nallowed,
                          const char *const *required, int nrequired, ParsedLine *out);
bool lex_has_field(const ParsedLine *line, const char *key);
const char *lex_field(const ParsedLine *line, const char *key);
StatusCode lex_require_choice(const char *value, const char *const *choices, int nchoices);

/* domain */
const char *dom_era_name(int era);
int64_t dom_clamp(int64_t value, int64_t lo, int64_t hi);
void dom_new_state(State *state, int era, Resources res);
void dom_new_structure(Structure *out, const char *id, const char *type, int level);
void dom_base_cost(const char *type, Resources *out);
void dom_scaled_cost(const char *type, int multiplier, Resources *out);
void dom_production(const Structure *st, int era, Resources *out);
int64_t dom_output_total(const Structure *st, int era);
int64_t dom_structure_value(const Structure *st);
int64_t dom_population(const Registry *reg);
int64_t dom_happiness(const Registry *reg, int famine);
int64_t dom_civ_score(const Registry *reg, const State *state);
int dom_era_after_score(int era, int64_t score);
bool dom_is_type(const char *type);

/* registry */
void reg_init(Registry *reg);
int reg_find(const Registry *reg, const char *id);
bool reg_has(const Registry *reg, const char *id);
Structure *reg_get(Registry *reg, const char *id, StatusCode *status);
StatusCode reg_add(Registry *reg, const Structure *st);
StatusCode reg_remove(Registry *reg, const char *id);
int reg_count(const Registry *reg);
int reg_levels(const Registry *reg, const char *type);
int reg_type_count(const Registry *reg, const char *type);
void reg_replace(Registry *reg, const Structure *items, int n);

/* operations */
void ops_resource_tail(const State *state, char *out, size_t cap);
void ops_add_resources(State *state, Resources gains);
StatusCode ops_build(OpsContext *ctx, const char *id, const char *type, char *line, size_t cap);
StatusCode ops_upgrade(OpsContext *ctx, const char *id, char *line, size_t cap);
StatusCode ops_demolish(OpsContext *ctx, const char *id, char *line, size_t cap);
StatusCode ops_tick(OpsContext *ctx, int turns, char (*lines)[MAX_LINE], int *nlines);

/* journal */
StatusCode jrn_init(Journal *journal, size_t capacity);
void jrn_free(Journal *journal);
void jrn_clear(Journal *journal);
StatusCode jrn_record(Journal *journal, const char *label, const State *state,
                      const Registry *reg);
StatusCode jrn_drop_last(Journal *journal);
size_t jrn_depth(const Journal *journal);
StatusCode jrn_rollback(Journal *journal, int count, Snapshot *out);

/* search */
StatusCode srch_filter(const Registry *reg, const char *type, const int *min_level,
                       Structure *out, int *n);
void srch_sort(Structure *items, int n, const char *key, const char *order, int era);
int srch_top(Structure *items, int n, int k);
void srch_row(const Structure *st, int era, char *out, size_t cap);
bool srch_valid_key(const char *key);
bool srch_valid_order(const char *order);

/* metrics */
void met_rollup(const int64_t *values, int n, Metrics *out);
StatusCode met_report(const State *state, const Registry *reg, char (*lines)[MAX_LINE],
                      int *nlines);

#endif

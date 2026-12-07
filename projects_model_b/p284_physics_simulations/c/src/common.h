#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_BODIES 256
#define HISTORY_LIMIT 64
#define TOKEN_COUNT 16
#define TOKEN_MAX 96
#define IDENT_MAX 32
#define SAFE_V 1000000LL
#define SAFE_X 1000000000000LL

typedef int64_t i64;

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_DUP_ID,
    ST_CAPACITY,
    ST_RANGE,
    ST_UNKNOWN,
    ST_NOMEM
} StatusCode;

typedef struct {
    char text[TOKEN_MAX];
} Token;

typedef struct {
    Token items[TOKEN_COUNT];
    int count;
} TokenList;

typedef struct {
    char key[32];
    char value[TOKEN_MAX];
} Pair;

typedef struct {
    Pair items[TOKEN_COUNT];
    int count;
} PairList;

typedef struct {
    char ident[IDENT_MAX + 1];
    i64 mass;
    i64 x;
    i64 v;
    i64 q;
} Body;

typedef struct {
    Body items[MAX_BODIES];
    int count;
} Registry;

typedef struct {
    i64 mass;
    i64 momentum;
    i64 energy;
} Totals;

typedef struct {
    Body *bodies;
    int count;
    i64 steps;
    i64 time;
} JournalEntry;

typedef struct {
    JournalEntry entries[HISTORY_LIMIT];
    int size;
} Journal;

typedef struct {
    Registry registry;
    Journal journal;
    i64 steps;
    i64 time;
} Engine;

enum {
    FIELD_MASS = 0,
    FIELD_X = 1,
    FIELD_V = 2,
    FIELD_Q = 3,
    FIELD_COUNT = 4
};

typedef enum {
    SORT_ID = 0,
    SORT_MASS,
    SORT_X,
    SORT_V,
    SORT_KE
} SortKey;

typedef struct {
    bool has_min[FIELD_COUNT];
    bool has_max[FIELD_COUNT];
    i64 min_value[FIELD_COUNT];
    i64 max_value[FIELD_COUNT];
} FilterSpec;

typedef struct {
    int matched;
    int visible_count;
    Body visible[MAX_BODIES];
} Ranked;

typedef struct {
    i64 bodies;
    i64 steps;
    i64 time;
    i64 mass;
    i64 momentum;
    i64 energy;
    i64 mean;
    i64 median;
    i64 p90;
    i64 outliers;
} Stats;

const char *st_name(StatusCode code);
StatusCode lex_split(const char *line, TokenList *out);
StatusCode lex_parse_int(const char *raw, i64 low, i64 high, i64 *out);
StatusCode lex_parse_id(const char *raw, char out[IDENT_MAX + 1]);
StatusCode lex_parse_pairs(const TokenList *tokens, PairList *out);
int lex_has(const PairList *pairs, const char *key);
const char *lex_get(const PairList *pairs, const char *key);
StatusCode lex_select(const PairList *pairs, const char *const *allowed, int na,
                      const char *const *required, int nr);
StatusCode lex_scalar(const PairList *pairs, const char *key, i64 low, i64 high,
                      bool has_default, i64 fallback, i64 *out);
StatusCode lex_literal(const PairList *pairs, const char *key,
                       const char *const *choices, int count, bool has_default,
                       const char *fallback, const char **out);

int dom_field_index(const char *name);
void dom_bounds(int field, i64 *low, i64 *high);
void dom_energy(const Body *body, i64 *out);
StatusCode dom_make_body(const char *ident, i64 mass, i64 x, i64 v, i64 q, Body *out);
StatusCode dom_update(const Body *base, const i64 values[FIELD_COUNT],
                      const bool flags[FIELD_COUNT], Body *out);
StatusCode dom_check_evolved(i64 x, i64 v);

void reg_init(Registry *reg);
StatusCode reg_ensure_new(const Registry *reg, const char *ident);
StatusCode reg_add(Registry *reg, const Body *body);
const Body *reg_find(const Registry *reg, const char *ident);
StatusCode reg_replace(Registry *reg, const Body *body);
StatusCode reg_remove(Registry *reg, const char *ident, Body *removed);
int reg_count(const Registry *reg);
void reg_snapshot(const Registry *reg, Body *out);
void reg_restore(Registry *reg, const Body *bodies, int count);
void reg_aggregate(const Registry *reg, Totals *out);

void jrn_init(Journal *journal);
StatusCode jrn_record(Journal *journal, const Body *bodies, int count,
                      i64 steps, i64 time);
StatusCode jrn_rewind(Journal *journal, int count, JournalEntry *out);
int jrn_size(const Journal *journal);
void jrn_free_entry(JournalEntry *entry);

void eng_init(Engine *engine);
StatusCode eng_register(Engine *engine, const Body *body);
StatusCode eng_update(Engine *engine, const char *ident,
                      const i64 values[FIELD_COUNT], const bool flags[FIELD_COUNT],
                      Body *revised);
StatusCode eng_remove(Engine *engine, const char *ident);
StatusCode eng_step(Engine *engine, i64 ticks, i64 gravity);
StatusCode eng_rollback(Engine *engine, int count);

void srch_spec_init(FilterSpec *spec);
void srch_set_min(FilterSpec *spec, int field, i64 value);
void srch_set_max(FilterSpec *spec, int field, i64 value);
bool srch_passes(const Body *body, const FilterSpec *spec);
StatusCode srch_sort_key(const char *name, SortKey *out);
StatusCode srch_select(const Registry *reg, const FilterSpec *spec, SortKey key,
                       bool descending, int limit, Ranked *out);

void met_evaluate(const Registry *reg, i64 steps, i64 time, Stats *out);
void met_body_line(const char *label, const Body *body, char *out, size_t cap);
void met_report_line(const Stats *stats, char *out, size_t cap);

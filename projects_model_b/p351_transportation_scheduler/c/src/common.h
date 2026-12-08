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

#define TOKEN_CAP 96
#define MAX_TOKENS 16
#define MAX_PAIRS 16

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef struct {
    char code[32];
} Err;

typedef struct {
    char key[24];
    char value[80];
} Pair;

typedef struct {
    Pair rows[MAX_PAIRS];
    int n;
} Pairs;

typedef struct {
    char id[33];
    char origin[33];
    char destination[33];
    char mode[8];
    int64_t distance_m;
    int64_t duration_min;
    int64_t cost_cents;
    int64_t seats;
} Trip;

typedef struct {
    Trip *items;
    int len;
    int cap;
} TripVec;

typedef struct {
    Trip *items;
    int len;
    int cap;
} Registry;

typedef struct {
    TripVec *frames;
    int len;
    int cap;
    int capacity;
} Journal;

typedef struct {
    Registry *reg;
    Journal *jrn;
} Engine;

typedef struct {
    bool has_mode;
    bool has_origin;
    bool has_destination;
    bool has_max_duration;
    bool has_max_cost;
    char mode[8];
    char origin[33];
    char destination[33];
    int64_t max_duration;
    int64_t max_cost;
} FilterSpec;

typedef struct {
    int64_t count;
    int64_t total_distance_m;
    int64_t total_duration_min;
    int64_t total_cost_cents;
    int64_t mean_cost_cents;
    int64_t median_cost_cents;
    int64_t p90_duration_min;
    int64_t outliers;
    int64_t modes[4];
} Stats;

void err_set(Err *err, const char *code);
bool err_failed(const Err *err);

bool vec_init(TripVec *vec);
bool vec_push(TripVec *vec, const Trip *trip);
void vec_free(TripVec *vec);

const Pair *pairs_find(const Pairs *pairs, const char *key);
bool lex_tokenize(const char *line, char tokens[][TOKEN_CAP], int *count, Err *err);
bool lex_parse_pairs(char tokens[][TOKEN_CAP], int count, Pairs *pairs, Err *err);
bool lex_int(const char *text, int64_t low, int64_t high, int64_t *out, Err *err);
bool lex_token(const char *text, int limit, char *out, size_t cap, Err *err);
bool lex_require_exact(const Pairs *pairs, const char *const *keys, int count, Err *err);
bool lex_optional(const Pairs *pairs, const char *const *keys, int count, Err *err);

int dom_mode_index(const char *mode);
int64_t dom_penalty(const char *mode);
bool dom_build(const Pairs *pairs, Trip *trip, Err *err);
bool dom_apply(const Trip *trip, const Pairs *pairs, Trip *out, Err *err);
int64_t dom_score(const Trip *trip);

bool reg_init(Registry *reg);
void reg_free(Registry *reg);
bool reg_contains(const Registry *reg, const char *id);
bool reg_add(Registry *reg, const Trip *trip, Err *err);
const Trip *reg_get(const Registry *reg, const char *id, Err *err);
bool reg_replace(Registry *reg, const Trip *trip, Err *err);
bool reg_remove(Registry *reg, const char *id, Err *err);
bool reg_snapshot(const Registry *reg, TripVec *out);
bool reg_restore(Registry *reg, const TripVec *state);
int reg_len(const Registry *reg);
void reg_mode_counts(const Registry *reg, int64_t counts[4]);

bool jrn_init(Journal *journal);
void jrn_free(Journal *journal);
bool jrn_record(Journal *journal, const TripVec *state, Err *err);
int jrn_depth(const Journal *journal);
bool jrn_rollback(Journal *journal, int64_t steps, TripVec *out, Err *err);

bool ops_register(Engine *engine, const Pairs *pairs, char id[33], Err *err);
bool ops_update(Engine *engine, const Pairs *pairs, char id[33], Err *err);
bool ops_remove(Engine *engine, const Pairs *pairs, char id[33], Err *err);
bool ops_rollback(Engine *engine, const Pairs *pairs, int64_t *steps, Err *err);

bool srch_filter(const Registry *reg, const FilterSpec *spec, TripVec *out);
StatusCode srch_plan(const Registry *reg, const char *origin, const char *destination,
                     int64_t max_duration, int64_t budget, Trip *out, int64_t *score);
void met_calculate(const TripVec *trips, Stats *stats);
void met_filter(const TripVec *trips, FILE *out);
void met_plan(const Trip *trip, int64_t score, FILE *out);
void met_report(const TripVec *trips, FILE *out);

#endif

#ifndef SIMUCHEM_COMMON_H
#define SIMUCHEM_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define ID_MAX 24
#define MAX_FIELDS 8
#define FIELD_KEY_MAX 16
#define FIELD_VALUE_MAX 48

typedef long long i64;

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_DUPLICATE,
    ST_STATE,
    ST_SYNTAX,
    ST_COMMAND,
    ST_RANGE
} StatusCode;

typedef struct {
    char key[FIELD_KEY_MAX];
    char value[FIELD_VALUE_MAX];
} Field;

typedef struct {
    char command[16];
    Field fields[MAX_FIELDS];
    int field_count;
} Request;

StatusCode lex_tokenize(const char *line, Request *request);
const char *lex_field(const Request *request, const char *key);
StatusCode lex_int_req(const Request *request, const char *key,
                       int low, int high, int *out);
StatusCode lex_int_opt(const Request *request, const char *key,
                       int low, int high, int fallback, int *out);
StatusCode lex_id(const Request *request, char *out);
StatusCode lex_require_keys(const Request *request,
                            const char *const *allowed, int allowed_count);
StatusCode lex_mode(const Request *request, const char *const *allowed,
                    int allowed_count, char *out);

typedef struct {
    char ident[ID_MAX + 1];
    int atoms;
    int temp;
    int pressure;
    int catalyst;
    int runs;
    i64 last_yield;
    i64 last_energy;
    i64 score;
    int simulated;
} Reaction;

typedef struct {
    i64 yield_bp;
    i64 energy;
    i64 score;
    i64 stability;
    i64 barrier;
} Metrics;

typedef struct {
    i64 yield_bp;
    i64 energy;
    i64 score;
} RunResult;

i64 dom_clamp(i64 low, i64 high, i64 value);
i64 dom_floor_div(i64 numerator, i64 denominator);
Metrics dom_metrics(int atoms, int temp, int pressure, int catalyst,
                    bool has_override, i64 override_yield);
bool dom_field_limits(const char *name, int *low, int *high);
void dom_rebalance(Reaction *reaction);
void dom_build(Reaction *reaction, const char *ident, int atoms, int temp,
               int pressure, int catalyst);
RunResult dom_simulate(Reaction *reaction, int cycles);

typedef struct {
    Reaction *items;
    int count;
    int capacity;
} Registry;

void reg_init(Registry *registry);
void reg_free(Registry *registry);
int reg_find(const Registry *registry, const char *ident);
bool reg_contains(const Registry *registry, const char *ident);
int reg_add(Registry *registry, const Reaction *reaction);
Reaction *reg_get(Registry *registry, const char *ident);
bool reg_remove(Registry *registry, const char *ident);
int reg_clone(const Registry *registry, Reaction **out_items, int *out_count);
void reg_replace(Registry *registry, Reaction *items, int count);
i64 reg_total_runs(const Registry *registry);

typedef struct {
    i64 revision;
    Reaction *items;
    int count;
} Snapshot;

typedef struct {
    Snapshot *entries;
    int count;
    int capacity;
    i64 revision;
} Journal;

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
bool jrn_record(Journal *journal, const Registry *registry);
bool jrn_can_rollback(const Journal *journal, int steps);
int jrn_rollback(Journal *journal, int steps, Reaction **out_items,
                 int *out_count);

typedef struct {
    Registry *registry;
    Journal *journal;
} Engine;

typedef struct {
    char **items;
    int count;
    int capacity;
} Lines;

void txt_init(Lines *lines);
bool txt_add(Lines *lines, const char *text);
void txt_free(Lines *lines);

StatusCode ops_define(Engine *engine, const Request *request, Lines *out);
StatusCode ops_run(Engine *engine, const Request *request, Lines *out);
StatusCode ops_update(Engine *engine, const Request *request, Lines *out);
StatusCode ops_remove(Engine *engine, const Request *request, Lines *out);
StatusCode ops_rollback(Engine *engine, const Request *request, Lines *out);

typedef struct {
    int position;
    Reaction item;
} Ranked;

int srch_rank_all(Reaction *items, int count);
int srch_top_k(const Reaction *items, int count, int k, Ranked **out);
int srch_filter_range(const Reaction *items, int count, i64 low, i64 high,
                      Reaction **out);
i64 srch_count_at_least(const Reaction *items, int count, i64 threshold);

i64 met_mean_floor(const i64 *values, int count);
i64 met_median_floor(const i64 *values, int count);
i64 met_percentile_nearest(const i64 *values, int count, int percent);
i64 met_outlier_count(const i64 *values, int count);
void met_summary_lines(const Reaction *items, int count, i64 total_runs,
                       Lines *out);
void met_stats_lines(const Reaction *items, int count, Lines *out);
void met_top_lines(const Reaction *items, int count, int k, Lines *out);
void met_range_lines(const Reaction *items, int count, i64 low, i64 high,
                     Lines *out);

#endif

#ifndef COMMON_H
#define COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_ID 24
#define MAX_PROVIDERS 64
#define MAX_QUOTES 60000
#define MAX_JOURNAL 4096
#define MAX_ARGS 8
#define ARG_KEY 32
#define ARG_VALUE 64
#define LINE_CAP 1024

typedef enum {
    ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY,
    ST_BAD_SYNTAX, ST_DUPLICATE, ST_UNKNOWN, ST_INTERNAL
} StatusCode;

typedef struct {
    char key[ARG_KEY];
    char value[ARG_VALUE];
} Arg;

typedef struct {
    int count;
    Arg items[MAX_ARGS];
} Args;

typedef struct {
    char ident[17];
    char mode[16];
    int64_t base;
    int64_t per_km;
    int64_t per_min;
    int64_t discount_bp;
} Provider;

typedef struct {
    char route[25];
    char provider[17];
    char mode[16];
    int64_t fare;
    bool best;
} Quote;

typedef struct {
    Provider providers[MAX_PROVIDERS];
    int provider_count;
    Quote quotes[MAX_QUOTES];
    int quote_count;
} Registry;

typedef struct {
    int kind;
    int index;
    int64_t old_discount;
    int old_count;
} JEntry;

typedef struct {
    JEntry entries[MAX_JOURNAL];
    int count;
} Journal;

typedef struct {
    Registry reg;
    Journal jrn;
} Engine;

typedef struct {
    int64_t count;
    int64_t min_fare;
    int64_t max_fare;
    int64_t mean;
    int64_t median;
    int64_t p90;
    int64_t routes;
} Stats;

typedef struct {
    char ident[17];
    int64_t wins;
} Row;

extern const Quote *srch_rows[MAX_QUOTES];

int lex_valid_id(const char *value, size_t limit);
StatusCode lex_parse(const char *line, char *command, Args *args);
StatusCode lex_require(const Args *args, const char *const *keys, int count);
StatusCode lex_int(const Args *args, const char *key, int64_t low, int64_t high,
                   int64_t *out);
StatusCode lex_text(const Args *args, const char *key, size_t limit,
                    char *out, size_t cap);
bool dom_mode_ok(const char *mode);
int64_t dom_fare(const Provider *provider, int64_t distance_m, int64_t duration_s);
StatusCode dom_registration(const Args *args, Provider *out);
StatusCode dom_update_request(const Args *args, char *ident, size_t cap,
                              int64_t *discount);
StatusCode dom_quote_request(const Args *args, char *route, size_t cap,
                             int64_t *distance, int64_t *duration);
StatusCode dom_filter_request(const Args *args, char *mode, size_t cap,
                              int64_t *maximum);
StatusCode dom_k_request(const Args *args, int *limit);
StatusCode dom_steps_request(const Args *args, int *steps);
Provider *reg_find(Registry *reg, const char *ident);
int reg_index(Registry *reg, const char *ident);
void reg_add_provider(Registry *reg, const Provider *provider);
void reg_remove_at(Registry *reg, int index);
void reg_add_quote(Registry *reg, const Quote *quote);
int reg_provider_count(const Registry *reg);
int reg_quote_count(const Registry *reg);
void jrn_provider(Journal *journal, int index);
void jrn_discount(Journal *journal, int index, int64_t old_discount);
void jrn_quotes(Journal *journal, int old_count);
int jrn_pop(Journal *journal, JEntry *entry);
int jrn_count(const Journal *journal);
StatusCode ops_register(Engine *engine, const Args *args);
StatusCode ops_update(Engine *engine, const Args *args);
StatusCode ops_quote(Engine *engine, const Args *args);
StatusCode ops_rollback(Engine *engine, const Args *args);
int srch_filter(Registry *reg, const char *mode, int64_t maximum);
int srch_leaderboard(Registry *reg, int limit, Row *rows, int cap);
void srch_stats(Registry *reg, Stats *stats);
const char *met_status_text(StatusCode status);
void met_best(const Quote *quote);
void met_rank(const Quote *quote, int rank);
void met_rollback(int undone, int remaining);
void met_filter(const Quote *const *rows, int count);
void met_leaderboard(const Row *rows, int count);
void met_report(const Stats *stats, int providers);
#endif

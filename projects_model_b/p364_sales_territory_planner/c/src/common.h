#ifndef TERRITORY_COMMON_H
#define TERRITORY_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define VALUE_MAX 1000000000LL
#define NAME_LEN 33
#define REP_LEN 25
#define TOKEN_LEN 48
#define MAX_TOKENS 16
#define MAX_TERR 1024
#define HISTORY_CAP 200
#define OUT_LEN 16384

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_SYNTAX,
    ST_RANGE,
    ST_DUP
} StatusCode;

typedef struct {
    char items[MAX_TOKENS][TOKEN_LEN];
    int count;
} TokenList;

typedef struct {
    char key[24];
    char value[TOKEN_LEN];
} Pair;

typedef struct {
    Pair items[MAX_TOKENS];
    int count;
} PairList;

typedef struct {
    char id[NAME_LEN];
    char region[NAME_LEN];
    char segment[NAME_LEN];
    char product[NAME_LEN];
    int64_t quota;
    char rep[REP_LEN];
    int64_t revenue;
    int64_t customers;
    int64_t share;
} Territory;

typedef struct {
    Territory items[MAX_TERR];
    int count;
    int64_t total_registered;
    int64_t total_removed;
} Registry;

typedef struct {
    Registry state;
    char action[16];
    char target[NAME_LEN];
} JournalEntry;

typedef struct {
    JournalEntry entries[HISTORY_CAP];
    int head;
    int count;
} Journal;

typedef struct {
    Registry reg;
    Journal journal;
} Engine;

typedef struct {
    int has_region;
    char region[NAME_LEN];
    int has_segment;
    char segment[NAME_LEN];
    int has_product;
    char product[NAME_LEN];
    int has_min_score;
    int64_t min_score;
} LeaderFilter;

typedef struct {
    int64_t count;
    int64_t quota;
    int64_t revenue;
    int64_t customers;
    int64_t attainment;
    int64_t mean;
    int64_t median;
    int64_t p90;
    int64_t low;
    int64_t history;
} Report;

StatusCode lex_tokenize(const char *line, TokenList *out);
StatusCode lex_parse_pairs(const TokenList *tokens, const char *allowed[],
                           int allowed_count, PairList *out);
StatusCode lex_parse_int(const char *raw, int64_t *out, int64_t low, int64_t high);
StatusCode lex_normalize_code(const char *value, char *out, size_t cap);
StatusCode lex_normalize_rep(const char *value, char *out, size_t cap);
bool lex_pair_has(const PairList *pairs, const char *key);
const char *lex_pair_get(const PairList *pairs, const char *key);
const char *lex_error_name(StatusCode status);

StatusCode dom_make(Territory *out, const char *id, const char *region,
                    const char *segment, const char *product, int64_t quota,
                    const char *rep, int64_t revenue, int64_t customers,
                    int64_t share);
StatusCode dom_set_field(Territory *entity, const char *key, int64_t value);
void dom_set_rep(Territory *entity, const char *rep);
int64_t dom_attainment(const Territory *entity);
int64_t dom_customer_bps(const Territory *entity);
int64_t dom_score(const Territory *entity);
const char *dom_coverage(int64_t score);

void reg_init(Registry *registry);
int reg_find(const Registry *registry, const char *id);
StatusCode reg_add(Registry *registry, const Territory *entity);
StatusCode reg_replace(Registry *registry, const Territory *entity);
StatusCode reg_remove(Registry *registry, const char *id);
size_t reg_count(const Registry *registry);

void jrn_init(Journal *journal);
void jrn_record(Journal *journal, const Registry *registry,
                const char *action, const char *target);
bool jrn_undo(Journal *journal, Registry *registry, int64_t steps);
int jrn_depth(const Journal *journal);

StatusCode srch_leaderboard(const Registry *registry, const LeaderFilter *filter,
                            int64_t limit, char *out, size_t cap);
StatusCode met_build(const Registry *registry, int64_t history, Report *out);
void met_format(const Report *report, char *out, size_t cap);

StatusCode ops_register(Engine *engine, const PairList *pairs, char *out, size_t cap);
StatusCode ops_update(Engine *engine, const PairList *pairs, char *out, size_t cap);
StatusCode ops_remove(Engine *engine, const PairList *pairs, char *out, size_t cap);
StatusCode ops_rollback(Engine *engine, const PairList *pairs, char *out, size_t cap);
StatusCode ops_leaderboard(Engine *engine, const PairList *pairs, char *out, size_t cap);
StatusCode ops_report(Engine *engine, char *out, size_t cap);

#endif

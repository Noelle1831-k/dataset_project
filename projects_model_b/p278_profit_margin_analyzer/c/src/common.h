#ifndef P278_COMMON_H
#define P278_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MARGIN_SCALE 10000
#define MAX_ID_LEN 32
#define MAX_AMOUNT 100000000LL
#define MAX_ENTITIES 2048
#define MAX_JOURNAL 2048
#define MAX_PARAMS 8
#define STRONG_BPS 3000
#define SOLID_BPS 2000
#define FAIR_BPS 1000

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_SYNTAX,
    ST_TYPE,
    ST_BOUNDS,
    ST_DUPLICATE,
    ST_CAPACITY,
    ST_ROLLBACK,
    ST_UNKNOWN
} StatusCode;

typedef struct {
    char key[16];
    char value[64];
} Param;

typedef struct {
    char command[16];
    Param params[MAX_PARAMS];
    int nparams;
} ParsedLine;

typedef struct {
    char id[MAX_ID_LEN + 1];
    int64_t revenue;
    int64_t cost;
} Entity;

typedef struct {
    Entity items[MAX_ENTITIES];
    size_t count;
} Registry;

typedef enum { JE_REGISTER = 0, JE_UPDATE, JE_REMOVE } JournalKind;

typedef struct {
    JournalKind kind;
    Entity old_entity;
    Entity new_entity;
    bool has_old;
    bool has_new;
} JournalEntry;

typedef struct {
    JournalEntry entries[MAX_JOURNAL];
    size_t count;
} Journal;

const char *lex_error(StatusCode status);
StatusCode lex_parse_line(const char *raw, ParsedLine *out);
const char *lex_param(const ParsedLine *line, const char *key);
StatusCode lex_check_keys(const ParsedLine *line, const char *const *allowed, size_t nallowed);
StatusCode lex_parse_i64(const char *raw, int64_t *out);
StatusCode lex_read_i64(const ParsedLine *line, const char *key, bool required,
                        int64_t fallback, int64_t minimum, int64_t maximum,
                        int64_t *out);
StatusCode lex_read_choice(const ParsedLine *line, const char *key,
                           const char *const *allowed, size_t nallowed,
                           const char *fallback, char *out, size_t out_size);

bool dom_valid_id(const char *id);
int64_t dom_trunc_div(int64_t numerator, int64_t denominator);
int64_t dom_margin_bps(int64_t revenue, int64_t cost);
void dom_format_pct(int64_t bps, char *buffer, size_t size);
const char *dom_grade(int64_t profit, int64_t bps);
const char *dom_alert(int64_t profit, int64_t bps);
int64_t dom_profit(const Entity *entity);
bool dom_build_entity(Entity *out, const char *id, int64_t revenue, int64_t cost);

void reg_init(Registry *registry);
size_t reg_count(const Registry *registry);
Entity *reg_find(Registry *registry, const char *id);
bool reg_add(Registry *registry, const Entity *entity);
bool reg_replace(Registry *registry, const Entity *entity);
bool reg_remove(Registry *registry, const char *id);
void reg_totals(const Registry *registry, int64_t *revenue, int64_t *cost);
size_t reg_loss_count(const Registry *registry);

void jrn_init(Journal *journal);
size_t jrn_count(const Journal *journal);
void jrn_record_register(Journal *journal, const Entity *entity);
void jrn_record_update(Journal *journal, const Entity *old_entity, const Entity *new_entity);
void jrn_record_remove(Journal *journal, const Entity *entity);
StatusCode jrn_rollback(Journal *journal, Registry *registry, int64_t steps);

StatusCode ops_register(Registry *registry, Journal *journal, const ParsedLine *line);
StatusCode ops_update(Registry *registry, Journal *journal, const ParsedLine *line);
StatusCode ops_remove(Registry *registry, Journal *journal, const ParsedLine *line);
StatusCode ops_rollback(Registry *registry, Journal *journal, const ParsedLine *line);

StatusCode srch_filter(Registry *registry, const ParsedLine *line);
StatusCode srch_leaderboard(Registry *registry, const ParsedLine *line);

int64_t met_mean_bps(const int64_t *values, size_t count);
int64_t met_median_bps(const int64_t *values, size_t count);
int64_t met_percentile_bps(const int64_t *values, size_t count, int percentile);
StatusCode met_report(Registry *registry, const ParsedLine *line);

#endif

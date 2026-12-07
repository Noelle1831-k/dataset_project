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

#define MAX_POINTS 64
#define MAX_SERIES 100
#define MAX_ID 24
#define MAX_NAME 32
#define MAX_TOKENS 16
#define TOKEN_SIZE 72
#define RESULT_LINES 110
#define RESULT_WIDTH 192

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_DUPLICATE,
    ST_LIMIT,
    ST_SYNTAX
} StatusCode;

typedef struct {
    char id[MAX_ID + 1];
    char name[MAX_NAME + 1];
    int64_t baseline;
    int64_t threshold;
    int64_t revision;
    int64_t points[MAX_POINTS];
    int npoints;
} Entity;

typedef struct {
    Entity items[MAX_SERIES];
    int count;
    int64_t created;
    int64_t deleted;
    int64_t mutations;
} Registry;

typedef struct {
    char operation[16];
    Registry *snapshot;
} JournalEntry;

typedef struct {
    JournalEntry entries[MAX_SERIES];
    int depth;
} Journal;

typedef struct {
    Registry *reg;
    Journal journal;
} Engine;

typedef struct {
    char command[17];
    char tokens[MAX_TOKENS][TOKEN_SIZE];
    int ntok;
} Lexed;

typedef struct {
    char keys[8][24];
    char vals[8][TOKEN_SIZE];
    int n;
} Pairs;

typedef struct {
    char filter[16];
    char sort[16];
    char order[8];
    int limit;
} Query;

typedef struct {
    int64_t n;
    int64_t mean;
    int64_t median;
    int64_t anomalies;
    int64_t maxdev;
    int64_t score;
    int64_t rate;
} Summary;

typedef struct {
    char text[RESULT_LINES][RESULT_WIDTH];
    int count;
    int stop;
} Result;

const char *lex_status_text(StatusCode status);
StatusCode lex_split(const char *line, Lexed *out);
StatusCode lex_parse_pairs(const Lexed *lexed, Pairs *out);
StatusCode lex_decode_int(const char *raw, int64_t low, int64_t high, int64_t *out);
StatusCode lex_decode_id(const char *raw);
StatusCode lex_decode_name(const char *raw);
StatusCode lex_require_keys(const Pairs *pairs, const char *const *required, int count);
StatusCode lex_allow_keys(const Pairs *pairs, const char *const *required, int nreq,
                          const char *const *optional, int nopt);

Entity dom_make(const char *id, const char *name, int64_t baseline, int64_t threshold);
bool dom_add_point(Entity *entity, int64_t value);
int64_t dom_deviation(const Entity *entity, int64_t value);
int dom_anomaly_count(const Entity *entity);
Entity dom_clone(const Entity *entity);
const char *dom_status(const Entity *entity);

void reg_init(Registry *reg);
int reg_size(const Registry *reg);
bool reg_has(const Registry *reg, const char *id);
Entity *reg_get(Registry *reg, const char *id);
bool reg_add(Registry *reg, const Entity *entity);
bool reg_remove(Registry *reg, const char *id);
void reg_mark_mutation(Registry *reg);
int reg_ordered(const Registry *reg, Entity *out);
Registry *reg_clone(const Registry *reg);
void reg_free(Registry *reg);
Entity *reg_create_series(Registry *reg, const char *id, const char *name,
                          int64_t baseline, int64_t threshold);

StatusCode jrn_record(Journal *journal, const char *operation, Registry *snapshot);
StatusCode jrn_rollback(Journal *journal, char *operation, size_t size, Registry **snapshot);
int jrn_depth(const Journal *journal);
void jrn_free(Journal *journal);

Summary met_summarize(const Entity *entity);
int64_t met_entity_score(const Entity *entity);
int64_t met_trunc_div(int64_t numerator, int64_t denominator);
void met_render_analysis(const Entity *entity, char *out, size_t size);
void met_render_item(const Entity *entity, char *out, size_t size);

StatusCode srch_parse_query(const Pairs *pairs, Query *query);
int srch_select(const Registry *reg, const Query *query, Entity *rows);
void srch_list(const Registry *reg, const Pairs *pairs, Result *result);

void ops_init(Engine *engine);
void ops_free(Engine *engine);
void ops_execute(Engine *engine, const char *command, const Pairs *pairs, Result *result);

#endif

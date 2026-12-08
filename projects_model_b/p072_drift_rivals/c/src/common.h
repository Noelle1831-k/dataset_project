#pragma once

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define LEX_MAX_OPTIONS 16
#define LEX_MAX_ID 16
#define LEX_MAX_LINE 2048

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_SYNTAX,
    ST_RANGE,
    ST_DUPLICATE,
    ST_UNKNOWN
} StatusCode;

typedef struct {
    char command[24];
    char keys[LEX_MAX_OPTIONS][24];
    char values[LEX_MAX_OPTIONS][40];
    int nopts;
} ParsedLine;

typedef struct {
    char id[LEX_MAX_ID + 1];
    char car[8];
    int64_t power;
    int64_t control;
    int64_t runs;
    int64_t total;
    int64_t best;
    int64_t last;
} Rival;

typedef struct {
    Rival *items;
    size_t count;
    size_t cap;
} Registry;

typedef struct {
    Registry before;
    char action[16];
} JournalEntry;

typedef struct {
    JournalEntry *items;
    size_t count;
    size_t cap;
} Journal;

typedef struct {
    char id[LEX_MAX_ID + 1];
    int64_t points;
    int64_t combo;
    bool clean;
} RunArgs;

typedef struct {
    char id[LEX_MAX_ID + 1];
    char field[16];
    int64_t value;
} UpdateArgs;

typedef struct {
    Rival *rows;
    size_t count;
    size_t eligible;
} RankedRows;

typedef struct {
    int64_t rivals;
    int64_t scored;
    int64_t runs;
    int64_t total;
    int64_t best;
    int64_t mean;
    int64_t median;
    int64_t p90;
    int64_t outliers;
} MetricsSummary;

StatusCode lex_split(const char *line, ParsedLine *out);
const char *lex_value(const ParsedLine *line, const char *key);
StatusCode lex_require_exact(const ParsedLine *line, const char *const *keys, size_t count);
StatusCode lex_only(const ParsedLine *line, const char *const *keys, size_t count);
StatusCode lex_i64(const char *raw, int64_t low, int64_t high, int64_t *out);
StatusCode lex_flag(const char *raw, bool *out);
StatusCode lex_identifier(const char *raw, char *out);
const char *lex_status_text(StatusCode status);

bool dom_is_car(const char *car);
StatusCode dom_make_rival(const ParsedLine *line, Rival *out);
StatusCode dom_parse_run(const ParsedLine *line, RunArgs *out);
StatusCode dom_parse_update(const ParsedLine *line, UpdateArgs *out);
int64_t dom_score_run(int64_t points, int64_t combo, int64_t control, bool clean);
int64_t dom_note_run(Rival *rival, int64_t points, int64_t combo, bool clean);

void reg_init(Registry *registry);
void reg_free(Registry *registry);
StatusCode reg_add(Registry *registry, const Rival *rival);
Rival *reg_find(Registry *registry, const char *id);
const Rival *reg_find_const(const Registry *registry, const char *id);
StatusCode reg_remove(Registry *registry, const char *id);
StatusCode reg_clone(const Registry *source, Registry *target);
void reg_replace(Registry *registry, const Registry *source);
size_t reg_size(const Registry *registry);
int64_t reg_run_total(const Registry *registry);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
StatusCode jrn_record(Journal *journal, const Registry *before, const char *action);
StatusCode jrn_rewind(Journal *journal, int64_t steps, Registry *registry);

StatusCode ops_register(Registry *registry, Journal *journal, const ParsedLine *line,
                        char *out, size_t cap);
StatusCode ops_run(Registry *registry, Journal *journal, const ParsedLine *line,
                   char *out, size_t cap);
StatusCode ops_update(Registry *registry, Journal *journal, const ParsedLine *line,
                      char *out, size_t cap);
StatusCode ops_remove(Registry *registry, Journal *journal, const ParsedLine *line,
                      char *out, size_t cap);
StatusCode ops_rollback(Registry *registry, Journal *journal, const ParsedLine *line,
                        char *out, size_t cap);

StatusCode srch_rank(const Registry *registry, int64_t top, const char *car, bool has_car,
                     int64_t minimum, RankedRows *out);
void srch_free(RankedRows *rows);

void met_evaluate(const Registry *registry, MetricsSummary *summary);
void met_stats_line(const MetricsSummary *summary, char *out, size_t cap);
void met_board_header(size_t count, size_t eligible, char *out, size_t cap);
void met_rank_line(size_t rank, const Rival *rival, char *out, size_t cap);

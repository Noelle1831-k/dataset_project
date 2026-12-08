#ifndef TURBO_COMMON_H
#define TURBO_COMMON_H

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

#define LEX_MAX_LINE 512
#define LEX_MAX_TOKEN 64
#define LEX_MAX_FIELDS 8
#define REG_MAX 96
#define JRN_LIMIT 128
#define RESP_MAX_LINES 80
#define RESP_LINE 128

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef struct {
    char key[16];
    char value[32];
} LexField;

typedef struct {
    LexField items[LEX_MAX_FIELDS];
    int count;
} LexFields;

typedef struct {
    char command[16];
    LexFields fields;
} LexRequest;

typedef struct {
    char id[13];
    char car[13];
    int64_t grip;
    int64_t power;
    int64_t style;
    int64_t runs;
    int64_t total;
    int64_t best;
} Driver;

typedef struct {
    Driver items[REG_MAX];
    int count;
} Registry;

typedef struct {
    char kind[12];
    char id[13];
    bool existed;
    Driver before;
} JournalEntry;

typedef struct {
    JournalEntry items[JRN_LIMIT];
    int count;
} Journal;

typedef struct {
    StatusCode status;
    bool stop;
    int count;
    char lines[RESP_MAX_LINES][RESP_LINE];
} Response;

typedef struct {
    Registry *registry;
    Journal *journal;
} OpsEngine;

typedef struct {
    int64_t drivers;
    int64_t runs;
    int64_t mean;
    int64_t median;
    int64_t p90;
    int64_t max;
} Metrics;

StatusCode lex_parse_request(const char *line, LexRequest *request, bool *blank);
const char *lex_field(const LexFields *fields, const char *key);
bool lex_is_ident(const char *value);
bool lex_parse_i64(const char *raw, int64_t low, int64_t high, int64_t *out);
bool lex_require(const LexFields *fields, const char *const *required, int required_count,
                 const char *const *optional, int optional_count);

bool dom_normalize_car(const char *value, char output[13]);
bool dom_normalize_track(const char *value, char output[13]);
Driver dom_build_driver(const char *id, const char *car, int64_t grip, int64_t power,
                        int64_t style);
int64_t dom_score_run(const Driver *driver, const char *track, int64_t entry,
                      int64_t angle, int64_t combo, int64_t clean);
void dom_apply_run(Driver *driver, int64_t points);

bool reg_add(Registry *registry, const Driver *driver);
Driver *reg_find(Registry *registry, const char *id);
bool reg_remove(Registry *registry, const char *id);
bool reg_restore(Registry *registry, const Driver *driver);
int reg_copy(const Registry *registry, Driver *output, int capacity);
int64_t reg_total_runs(const Registry *registry);

bool jrn_record(Journal *journal, const char *kind, const char *id, const Driver *driver);
bool jrn_pop(Journal *journal, JournalEntry *output);
int jrn_depth(const Journal *journal);

StatusCode ops_register(OpsEngine *engine, const LexFields *fields, Response *response);
StatusCode ops_tune(OpsEngine *engine, const LexFields *fields, Response *response);
StatusCode ops_run(OpsEngine *engine, const LexFields *fields, Response *response);
StatusCode ops_undo(OpsEngine *engine, Response *response);

StatusCode srch_filter(const Registry *registry, const LexFields *fields, Response *response);
StatusCode srch_leaderboard(const Registry *registry, const LexFields *fields, Response *response);

void resp_clear(Response *response);
void resp_addf(Response *response, const char *format, ...);
void met_percentile(const int64_t *sorted_values, int count, int basis, int64_t *output);
Metrics met_compute(const Driver *drivers, int count);
void met_format_item(const Driver *driver, char *output, size_t capacity);
void met_format_rank(int position, const Driver *driver, char *output, size_t capacity);
void met_format_stats(const Metrics *metrics, char *output, size_t capacity);

#endif

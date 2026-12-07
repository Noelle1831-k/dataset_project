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

#define MAX_ID 17
#define MAX_NAME 17
#define MAX_POINTS 32
#define MAX_DATASETS 64
#define MAX_FIELDS 16
#define MAX_FIELD 512
#define MAX_JOURNAL 1536
#define SCORE_CAP 10000

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_DUPLICATE,
    ST_SYNTAX,
    ST_FULL
} StatusCode;

typedef struct {
    char id[MAX_ID];
    char name[MAX_NAME];
    int64_t values[MAX_POINTS];
    int n;
    int sensitivity;
} Dataset;

typedef struct {
    Dataset items[MAX_DATASETS];
    int count;
} Registry;

typedef struct {
    char kind[8];
    char ident[MAX_ID];
    Dataset snapshot;
    bool has_snapshot;
} JournalEntry;

typedef struct {
    JournalEntry entries[MAX_JOURNAL];
    int count;
} Journal;

typedef struct {
    Registry registry;
    Journal journal;
} OperationEngine;

typedef struct {
    char command[16];
    char fields[MAX_FIELDS][MAX_FIELD];
    int field_count;
} Lexed;

typedef struct {
    char keys[MAX_FIELDS][32];
    char values[MAX_FIELDS][MAX_FIELD];
    int count;
} Args;

typedef struct {
    int n;
    int64_t mean;
    int64_t median;
    int64_t mad;
    int threshold;
    int scores[MAX_POINTS];
    int anomalies;
    int rate;
    int max_score;
    char status[16];
} Stats;

const char *lex_status_code(StatusCode status);
StatusCode lex_line(const char *line, Lexed *out);
StatusCode lex_parse_pairs(const Lexed *lexed, Args *out);
const char *args_get(const Args *args, const char *key);
bool args_has(const Args *args, const char *key);
StatusCode lex_decode_int(const char *text, int64_t low, int64_t high, int64_t *out);
StatusCode lex_decode_id(const char *text, char *out);
StatusCode lex_decode_values(const char *text, int64_t *values, int *count);

StatusCode dom_build(Dataset *out, const char *ident, const char *name,
                     const int64_t *values, int count, int sensitivity);
void dom_clone(Dataset *out, const Dataset *source);
int dom_threshold(int sensitivity);
const char *dom_classify(int score, int sensitivity);

void reg_init(Registry *registry);
Dataset *reg_find(Registry *registry, const char *ident);
StatusCode reg_put(Registry *registry, const Dataset *dataset);
bool reg_remove(Registry *registry, const char *ident);
bool reg_contains(const Registry *registry, const char *ident);
int reg_count(const Registry *registry);
int reg_collect(Registry *registry, Dataset *out, int capacity);

void jrn_init(Journal *journal);
void jrn_record_create(Journal *journal, const char *ident);
void jrn_record_update(Journal *journal, const Dataset *dataset);
void jrn_record_remove(Journal *journal, const Dataset *dataset);
int jrn_count(const Journal *journal);
int jrn_rollback(Journal *journal, Registry *registry, int steps);

void ops_init(OperationEngine *engine);
StatusCode ops_register(OperationEngine *engine, const Args *args, char *line, size_t cap);
StatusCode ops_update(OperationEngine *engine, const Args *args, char *line, size_t cap);
StatusCode ops_remove(OperationEngine *engine, const Args *args, char *line, size_t cap);
StatusCode ops_rollback(OperationEngine *engine, const Args *args, char *line, size_t cap);

int64_t met_median(const int64_t *values, int count);
void met_compute(const Dataset *dataset, Stats *stats);
void met_print_report(FILE *out, const Dataset *dataset, const Stats *stats);
void met_print_filter_row(FILE *out, const Dataset *dataset, const Stats *stats);
int met_metric_value(const Stats *stats, const char *mode);
void met_print_rank_row(FILE *out, int position, const Dataset *dataset,
                        const Stats *stats, const char *mode);

StatusCode srch_filter(Registry *registry, const Args *args, FILE *out);
StatusCode srch_rank(Registry *registry, const Args *args, FILE *out);

StatusCode run_stream(FILE *input, FILE *output);

#endif

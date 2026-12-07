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
#include <errno.h>

#define P218_MAX_ID 48
#define P218_MAX_LABEL 64
#define P218_MAX_PARAMS 8
#define P218_MAX_KEY 32
#define P218_MAX_VALUE 96
#define P218_MAX_LINE 4096
#define P218_MAX_SAMPLES 20000

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_LIMIT,
    ST_EXISTS,
    ST_NO_HISTORY,
    ST_UNKNOWN
} StatusCode;

typedef struct {
    char key[P218_MAX_KEY];
    char value[P218_MAX_VALUE];
} LexParam;

typedef struct {
    char command[P218_MAX_KEY];
    LexParam params[P218_MAX_PARAMS];
    int count;
} LexLine;

typedef struct Dataset {
    char ident[P218_MAX_ID + 1];
    char name[P218_MAX_LABEL + 1];
    char group[P218_MAX_LABEL + 1];
    int64_t *values;
    unsigned char *missing;
    int count;
    int capacity;
} Dataset;

typedef struct {
    Dataset **items;
    int size;
} RegistrySnapshot;

typedef struct {
    char label[80];
    RegistrySnapshot state;
} JournalEntry;

typedef struct {
    Dataset **items;
    int size;
    int capacity;
} Registry;

typedef struct {
    JournalEntry *entries;
    int count;
    int capacity;
    int limit;
} Journal;

typedef struct {
    int64_t count;
    int64_t present;
    int64_t missing;
    int64_t missing_bp;
    int64_t mean_x100;
    int64_t median_x100;
    int64_t minimum;
    int64_t maximum;
    int64_t range;
    int64_t outliers;
} MetricStats;

const char *status_code(StatusCode status);

StatusCode lex_tokenize(const char *line, LexLine *out);
StatusCode lex_int(const char *text, const char *name, int64_t minimum, int64_t maximum, int64_t *out);
StatusCode lex_value(const char *text, bool *missing, int64_t *out);
const char *lex_get(const LexLine *line, const char *key);
bool lex_has(const LexLine *line, const char *key);
StatusCode lex_check_allowed(const LexLine *line, const char *const *allowed, size_t allowed_count);
StatusCode lex_require(const LexLine *line, const char *const *required, size_t required_count);
StatusCode lex_id(const char *text, char *out, size_t capacity);
StatusCode lex_label(const char *text, char *out, size_t capacity);

Dataset *dom_create(const char *ident, const char *name, const char *group);
Dataset *dom_clone(const Dataset *source);
void dom_free(Dataset *dataset);
StatusCode dom_append(Dataset *dataset, bool missing, int64_t value);
StatusCode dom_replace(Dataset *dataset, int64_t index, bool missing, int64_t value);
int dom_present_count(const Dataset *dataset);
int dom_present_values(const Dataset *dataset, int64_t *out);

void reg_init(Registry *registry);
void reg_free(Registry *registry);
bool reg_add(Registry *registry, Dataset *dataset);
Dataset *reg_find(Registry *registry, const char *ident);
bool reg_remove(Registry *registry, const char *ident);
Dataset **reg_sorted(Registry *registry, int *count);
void reg_snapshot_capture(Registry *registry, RegistrySnapshot *snapshot);
void reg_snapshot_free(RegistrySnapshot *snapshot);
void reg_restore(Registry *registry, const RegistrySnapshot *snapshot);

void jrn_init(Journal *journal, int limit);
void jrn_free(Journal *journal);
StatusCode jrn_record(Journal *journal, const char *label, Registry *registry);
StatusCode jrn_undo(Journal *journal, int64_t steps, Registry *registry);
int jrn_depth(const Journal *journal);

StatusCode ops_register(Registry *registry, Journal *journal, const LexLine *line, char *out, size_t capacity);
StatusCode ops_update(Registry *registry, Journal *journal, const LexLine *line, char *out, size_t capacity);
StatusCode ops_remove(Registry *registry, Journal *journal, const LexLine *line, char *out, size_t capacity);
StatusCode ops_rollback(Registry *registry, Journal *journal, const LexLine *line, char *out, size_t capacity);

StatusCode met_summarize(const Dataset *dataset, int64_t band, MetricStats *stats);
int64_t met_metric_value(const MetricStats *stats, const char *metric);
StatusCode met_profile_line(const Dataset *dataset, int64_t band, char *out, size_t capacity);

StatusCode srch_filter(Registry *registry, const LexLine *line, FILE *stream);
StatusCode srch_rank(Registry *registry, const LexLine *line, FILE *stream);

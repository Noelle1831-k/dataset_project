#ifndef P214_COMMON_H
#define P214_COMMON_H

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

#define MAX_VALUE 1000000000LL
#define MIN_VALUE (-1000000000LL)
#define MAX_STEPS 10000LL
#define MAX_ROWS 1000
#define MAX_DATASETS 128
#define MAX_ID 16
#define MAX_NAME 32
#define ALERT_MAGNITUDE 500000000LL
#define MAX_TOKENS 16
#define MAX_OUT_LINES 4
#define MAX_OUT_TEXT 256

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_INTERNAL
} StatusCode;

typedef struct {
    char key[MAX_ID + 1];
    int64_t value;
    char tag[MAX_ID + 1];
} Observation;

typedef struct {
    char dataset_id[MAX_ID + 1];
    char name[MAX_NAME + 1];
    Observation *rows;
    int count;
    bool active;
} Dataset;

typedef struct {
    Dataset datasets[MAX_DATASETS];
    int count;
    int64_t created_total;
    int64_t removed_total;
} Registry;

typedef enum {
    JRN_REGISTER = 0,
    JRN_APPEND,
    JRN_UPDATE,
    JRN_REMOVE
} JournalKind;

typedef struct {
    JournalKind kind;
    char dataset_id[MAX_ID + 1];
    char key[MAX_ID + 1];
    char tag[MAX_ID + 1];
    int64_t value;
    int64_t old_value;
    char old_tag[MAX_ID + 1];
} JournalEntry;

typedef struct {
    JournalEntry *entries;
    int count;
    int capacity;
} Journal;

typedef struct {
    char lines[MAX_OUT_LINES][MAX_OUT_TEXT];
    int count;
} Output;

static inline void out_reset(Output *out) {
    out->count = 0;
}

static inline void out_push(Output *out, const char *fmt, ...) {
    if (out->count >= MAX_OUT_LINES) {
        return;
    }
    va_list args;
    va_start(args, fmt);
    vsnprintf(out->lines[out->count], MAX_OUT_TEXT, fmt, args);
    va_end(args);
    out->count += 1;
}

int lex_split(char *line, char **tokens, int max_tokens);
bool lex_parse_int(const char *text, int64_t *value);
bool lex_digits_only(const char *text);
bool lex_valid_id(const char *text, size_t limit);
bool lex_valid_name(const char *text);
int64_t lex_trunc_div(int64_t numerator, int64_t denominator);

bool dom_init_dataset(Dataset *dataset, const char *dataset_id, const char *name);
void dom_free_dataset(Dataset *dataset);
Observation *dom_get(Dataset *dataset, const char *key);
bool dom_put(Dataset *dataset, const Observation *observation);
bool dom_discard(Dataset *dataset, const char *key, Observation *removed);
void dom_build_observation(Observation *observation, const char *key,
                           int64_t value, const char *tag);
bool dom_is_filter_op(const char *op);
bool dom_alert_for(int64_t value);

void reg_init(Registry *registry);
bool reg_create(Registry *registry, const char *dataset_id, const char *name);
Dataset *reg_get(Registry *registry, const char *dataset_id);
bool reg_remove(Registry *registry, const char *dataset_id);
int reg_dataset_count(const Registry *registry);
int64_t reg_observation_count(const Registry *registry);
void reg_destroy(Registry *registry);

void jrn_init(Journal *journal);
void jrn_destroy(Journal *journal);
bool jrn_record_register(Journal *journal, const char *dataset_id);
bool jrn_record_append(Journal *journal, const char *dataset_id, const char *key);
bool jrn_record_update(Journal *journal, const char *dataset_id, const char *key,
                       int64_t old_value, const char *old_tag);
bool jrn_record_remove(Journal *journal, const char *dataset_id, const char *key,
                       int64_t value, const char *tag);
int jrn_size(const Journal *journal);
JournalEntry jrn_pop_last(Journal *journal);
bool jrn_apply_undo(const JournalEntry *entry, Registry *registry);

StatusCode ops_register(Registry *registry, Journal *journal, char **args,
                        int argc, Output *out);
StatusCode ops_append(Registry *registry, Journal *journal, char **args,
                      int argc, Output *out);
StatusCode ops_update(Registry *registry, Journal *journal, char **args,
                      int argc, Output *out);
StatusCode ops_remove(Registry *registry, Journal *journal, char **args,
                      int argc, Output *out);
StatusCode ops_rollback(Registry *registry, Journal *journal, char **args,
                        int argc, Output *out);

bool srch_compare_value(int64_t value, const char *op, int64_t threshold);
int srch_filter(Dataset *dataset, const char *op, int64_t threshold,
                const char *tag, Observation *matches);
int srch_top_values(Dataset *dataset, int limit, Observation *ordered);

typedef struct {
    int rows;
    int64_t sum;
    int64_t mean;
    int64_t median;
    int64_t p25;
    int64_t p75;
    int64_t min_value;
    int64_t max_value;
    int64_t outliers;
} Stats;

int64_t met_median_sorted(const int64_t *values, int count);
int64_t met_percentile_sorted(const int64_t *values, int count, int percent);
void met_summarize(const Dataset *dataset, Stats *stats);
void met_print_report(const char *dataset_id, const Stats *stats);
void met_print_filter(const Observation *matches, int count);

#endif

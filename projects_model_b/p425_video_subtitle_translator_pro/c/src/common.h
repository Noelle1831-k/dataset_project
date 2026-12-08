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

#define MAX_ID 16
#define MAX_ARGS 12
#define ARG_KEY_SIZE 24
#define ARG_VALUE_SIZE 64
#define RESULT_MAX_LINES 128
#define RESULT_LINE_SIZE 256
#define STATUS_TEXT_SIZE 10

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_SYNTAX,
    ST_COMMAND,
    ST_EXISTS,
    ST_NOT_FOUND,
    ST_STATE,
    ST_HISTORY
} StatusCode;

typedef struct {
    char id[MAX_ID + 1];
    char lang[3];
    int64_t total;
    int64_t chars;
    int64_t translated;
    int64_t quality;
    int64_t attempts;
    char status[STATUS_TEXT_SIZE];
    int64_t final_score;
} Job;

typedef struct {
    bool exists;
    Job job;
} Snapshot;

typedef struct {
    char command[32];
    int arg_count;
    char keys[MAX_ARGS][ARG_KEY_SIZE];
    char values[MAX_ARGS][ARG_VALUE_SIZE];
    char error[16];
} Parsed;

typedef struct {
    bool ok;
    int count;
    char lines[RESULT_MAX_LINES][RESULT_LINE_SIZE];
} Result;

const char *lex_trim(char *text);
StatusCode lex_parse_line(char *line, Parsed *parsed);
bool lex_parse_uint(const char *text, int64_t maximum, int64_t *value);
bool lex_parse_id(const char *text, char *value);
bool lex_parse_lang(const char *text, char *value);
const char *parsed_get(const Parsed *parsed, const char *key);
bool lex_require_keys(const Parsed *parsed, const char *const *keys, int count);
bool lex_reject_extra(const Parsed *parsed, const char *const *keys, int count);

Job dom_make_job(const char *id, const char *lang, int64_t total, int64_t chars);
Snapshot dom_snapshot(const Job *job);
const char *dom_derive_status(int64_t translated, int64_t quality, int64_t total);
int64_t dom_coverage_bps(const Job *job);
int64_t dom_projected_score(const Job *job);
int64_t dom_score_of(const Job *job);
void dom_progress_text(const Job *job, char *buffer, size_t size);
bool dom_valid_status(const char *status);
int dom_status_index(const char *status);

typedef struct {
    Job *jobs;
    size_t count;
    size_t capacity;
} Registry;

void reg_init(Registry *registry);
void reg_free(Registry *registry);
bool reg_add(Registry *registry, const Job *job);
Job *reg_get(Registry *registry, const char *job_id);
bool reg_has(const Registry *registry, const char *job_id);
bool reg_remove(Registry *registry, const char *job_id);
void reg_put(Registry *registry, const Job *job);
size_t reg_count(const Registry *registry);
Job *reg_values(const Registry *registry, size_t *out_count);
Snapshot reg_snapshot(const Registry *registry, const char *job_id);
void reg_restore(Registry *registry, const char *job_id, const Snapshot *snapshot);
void reg_totals(const Registry *registry, int64_t *total, int64_t *translated);
void reg_status_counts(const Registry *registry, int64_t counts[6]);

typedef struct {
    char job_id[MAX_ID + 1];
    Snapshot before;
    char action[16];
} JournalEntry;

typedef struct {
    JournalEntry *entries;
    size_t count;
    size_t capacity;
} Journal;

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
void jrn_record(Journal *journal, const char *job_id, const Snapshot *before, const char *action);
int64_t jrn_count_for(const Journal *journal, const char *job_id);
bool jrn_take(Journal *journal, const char *job_id, int64_t steps, Snapshot *before);

void res_fail(Result *result, const char *code);
bool res_add(Result *result, const char *line);

StatusCode ops_register(Registry *registry, Journal *journal, const Parsed *parsed, Result *result);
StatusCode ops_update(Registry *registry, Journal *journal, const Parsed *parsed, Result *result);
StatusCode ops_finalize(Registry *registry, Journal *journal, const Parsed *parsed, Result *result);
StatusCode ops_remove(Registry *registry, Journal *journal, const Parsed *parsed, Result *result);
StatusCode ops_rollback(Registry *registry, Journal *journal, const Parsed *parsed, Result *result);

StatusCode srch_filter(Registry *registry, const Parsed *parsed, Result *result);

void met_format_job(const Job *job, char *buffer, size_t size);
int64_t met_mean_int(const int64_t *values, size_t count);
int64_t met_median_int(const int64_t *values, size_t count);
int64_t met_percentile_int(const int64_t *values, size_t count, int percent);
StatusCode met_evaluate(Registry *registry, Result *result);

#endif

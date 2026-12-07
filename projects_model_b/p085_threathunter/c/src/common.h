#ifndef THREATHUNTER_COMMON_H
#define THREATHUNTER_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define TH_MAX_TOKENS 32
#define TH_TOKEN_LEN 64
#define TH_MAX_ARGS 16
#define TH_KEY_LEN 24
#define TH_VALUE_LEN 64
#define TH_REG_CAP 1024
#define TH_JRN_CAP 2048

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_DUPLICATE,
    ST_EMPTY
} StatusCode;

typedef struct {
    char id[25];
    int severity;
    int confidence;
    char status[16];
    char source[33];
    char host[33];
} Threat;

typedef struct {
    char items[TH_MAX_TOKENS][TH_TOKEN_LEN];
    int count;
} TokenList;

typedef struct {
    char keys[TH_MAX_ARGS][TH_KEY_LEN];
    char values[TH_MAX_ARGS][TH_VALUE_LEN];
    int count;
} Args;

typedef struct {
    Threat items[TH_REG_CAP];
    int count;
} RecordList;

typedef struct {
    Threat items[TH_REG_CAP];
    int count;
} Registry;

typedef struct {
    char id[25];
    bool existed;
    Threat before;
} JournalEntry;

typedef struct {
    JournalEntry entries[TH_JRN_CAP];
    int count;
} Journal;

typedef struct {
    bool has_severity_min;
    bool has_severity_max;
    bool has_confidence_min;
    bool has_confidence_max;
    int severity_min;
    int severity_max;
    int confidence_min;
    int confidence_max;
    bool has_status;
    bool has_source;
    bool has_host;
    char status[16];
    char source[33];
    char host[33];
    char sort[24];
    int limit;
} FilterSpec;

typedef struct {
    int total;
    int open_count;
    int investigating;
    int mitigated;
    int closed;
    int avg_confidence;
    int median_confidence;
    int p90_confidence;
    int64_t total_risk;
    int64_t max_risk;
} Metrics;

void lex_trim(char *text);
StatusCode lex_tokenize(const char *line, TokenList *tokens);
StatusCode lex_parse_args(const TokenList *tokens, int start, Args *args);
const char *arg_get(const Args *args, const char *key);
const char *arg_require(const Args *args, const char *key);
StatusCode arg_ensure_known(const Args *args, const char *const *allowed);
StatusCode lex_decode_int(const char *raw, int64_t *value);
StatusCode lex_bounded(int64_t value, int64_t low, int64_t high, int64_t *out);
StatusCode lex_store_id(const char *raw, char out[25]);
StatusCode lex_store_text(const char *raw, char out[33]);

StatusCode dom_validate_status(const char *raw, char out[16]);
int dom_severity(int value);
int dom_confidence(int value);
int64_t dom_risk(const Threat *threat);
StatusCode dom_make_record(const Args *args, Threat *record);
StatusCode dom_apply_update(Threat *record, const Args *args);
int dom_id_cmp(const char *left, const char *right);

void reg_init(Registry *registry);
int reg_size(const Registry *registry);
Threat *reg_get(Registry *registry, const char *id);
StatusCode reg_add(Registry *registry, const Threat *record);
StatusCode reg_put(Registry *registry, const Threat *record);
StatusCode reg_remove(Registry *registry, const char *id);
StatusCode reg_values(const Registry *registry, RecordList *out);

void jrn_init(Journal *journal);
int jrn_size(const Journal *journal);
bool jrn_empty(const Journal *journal);
StatusCode jrn_push(Journal *journal, const char *id, const Threat *before);
StatusCode jrn_rollback(Journal *journal, Registry *registry, int steps);

StatusCode ops_register(Registry *registry, Journal *journal, const TokenList *tokens, int start, char *out, size_t cap);
StatusCode ops_update(Registry *registry, Journal *journal, const TokenList *tokens, int start, char *out, size_t cap);
StatusCode ops_remove(Registry *registry, Journal *journal, const TokenList *tokens, int start, char *out, size_t cap);
StatusCode ops_rollback(Registry *registry, Journal *journal, const TokenList *tokens, int start, char *out, size_t cap);

StatusCode srch_parse_filter(const TokenList *tokens, int start, FilterSpec *spec);
bool srch_matches(const Threat *threat, const FilterSpec *spec);
void srch_sort(RecordList *records, const char *mode);
StatusCode srch_filter(Registry *registry, const FilterSpec *spec, RecordList *out);
StatusCode srch_parse_leaderboard(const TokenList *tokens, int start, int *top);
StatusCode srch_rank(Registry *registry, int top, RecordList *out);

void met_compute(const Registry *registry, Metrics *metrics);
void met_render_summary(const Metrics *metrics, char *out, size_t cap);
void met_render_threat(const Threat *threat, char *out, size_t cap);

#endif

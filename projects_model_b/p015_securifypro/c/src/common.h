#ifndef SECURIFY_COMMON_H
#define SECURIFY_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define LINE_MAX_TEXT 1024
#define COMMAND_MAX 20
#define KEY_MAX 24
#define VALUE_MAX 96
#define MAX_PAIRS 8
#define MAX_ASSETS 2048
#define MAX_JOURNAL 8192
#define ID_MAX 25
#define KIND_MAX 10
#define STATUS_MAX 8

typedef enum {
    ST_OK = 0,
    ST_CMD,
    ST_SYNTAX,
    ST_FIELD,
    ST_ARG,
    ST_TYPE,
    ST_RANGE,
    ST_VALUE,
    ST_DUP,
    ST_NOTFOUND,
    ST_EMPTY,
    ST_INTERNAL
} StatusCode;

typedef struct {
    char key[KEY_MAX];
    char value[VALUE_MAX];
} Pair;

typedef struct {
    char command[COMMAND_MAX];
    Pair pairs[MAX_PAIRS];
    int npairs;
} LineInput;

typedef struct {
    char asset_id[ID_MAX];
    char kind[KIND_MAX];
    int64_t criticality;
    int64_t exposure;
    int64_t threat;
} Asset;

typedef struct {
    int active;
    Asset asset;
} AssetSlot;

typedef struct {
    AssetSlot slots[MAX_ASSETS];
    int count;
} Registry;

typedef struct {
    char operation[16];
    char asset_id[ID_MAX];
    bool has_before;
    Asset before;
} JournalEntry;

typedef struct {
    JournalEntry entries[MAX_JOURNAL];
    int count;
} JournalLog;

typedef struct {
    StatusCode status;
    char line[256];
} OpResult;

typedef struct {
    int64_t total;
    int64_t safe;
    int64_t watch;
    int64_t alert;
    int64_t mean;
    int64_t median;
    int64_t p90;
    int64_t maximum;
} Summary;

StatusCode lex_tokenize(const char *line, LineInput *out);
StatusCode lex_parse_int(const char *raw, int64_t *out);
StatusCode lex_parse_id(const char *raw, char out[ID_MAX]);
StatusCode lex_parse_bounded(const LineInput *line, const char *key,
                             int64_t low, int64_t high, bool has_default,
                             int64_t fallback, int64_t *out);
StatusCode lex_reject_unknown(const LineInput *line, const char *const *allowed);
StatusCode lex_require_keys(const LineInput *line, const char *const *required);
bool lex_has_key(const LineInput *line, const char *key);
const char *lex_value(const LineInput *line, const char *key);
const char *lex_status_text(StatusCode code);

StatusCode dom_normalize_kind(const char *raw, char out[KIND_MAX]);
StatusCode dom_parse_status(const char *raw, char out[STATUS_MAX]);
StatusCode dom_build_asset(const char *asset_id, const char *kind,
                           int64_t criticality, int64_t exposure, int64_t threat,
                           Asset *out);
bool dom_invariant_ok(const Asset *asset);
int64_t dom_risk(const Asset *asset);
void dom_status_of(const Asset *asset, char out[STATUS_MAX]);
void dom_classify(int64_t score, char out[STATUS_MAX]);

void reg_init(Registry *registry);
int reg_put(Registry *registry, const Asset *asset);
const Asset *reg_get(const Registry *registry, const char *asset_id);
bool reg_contains(const Registry *registry, const char *asset_id);
bool reg_remove(Registry *registry, const char *asset_id);
int reg_count(const Registry *registry);
int reg_alert_count(const Registry *registry);
void reg_state_counts(const Registry *registry, int *safe, int *watch, int *alert);

void jrn_init(JournalLog *journal);
bool jrn_record(JournalLog *journal, const char *operation,
                const char *asset_id, bool has_before, const Asset *before);
bool jrn_pop(JournalLog *journal, JournalEntry *out);
int jrn_size(const JournalLog *journal);
bool jrn_empty(const JournalLog *journal);
const char *jrn_last_operation(const JournalLog *journal);

OpResult ops_register(Registry *registry, JournalLog *journal, const LineInput *line);
OpResult ops_update(Registry *registry, JournalLog *journal, const LineInput *line);
OpResult ops_remove(Registry *registry, JournalLog *journal, const LineInput *line);
OpResult ops_rollback(Registry *registry, JournalLog *journal, const LineInput *line);

int srch_filter_print(const Registry *registry, const char *kind, const char *status,
                      bool has_min, int64_t minimum, bool has_max, int64_t maximum);
int srch_leaderboard_print(const Registry *registry, int64_t limit);
void srch_risk_extremes(const Registry *registry, int64_t *minimum, int64_t *maximum);

Summary met_summary(const Registry *registry);
int met_alert_count(const Registry *registry);
void met_format_summary(const Registry *registry, char out[], size_t cap);
void met_format_asset(const Asset *asset, char out[], size_t cap);
void met_format_rank(int64_t rank, const Asset *asset, char out[], size_t cap);
void met_format_report(const Asset *asset, char out[], size_t cap);

#endif

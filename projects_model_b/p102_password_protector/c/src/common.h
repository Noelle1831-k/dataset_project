#ifndef PASSWORD_PROTECTOR_COMMON_H
#define PASSWORD_PROTECTOR_COMMON_H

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

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_EXISTS,
    ST_SYNTAX,
    ST_TYPE,
    ST_RANGE,
    ST_UNKNOWN,
    ST_INTERNAL
} StatusCode;

extern StatusCode g_status;
extern const char *g_error_code;

void err_clear(void);
void err_set(StatusCode status, const char *code);
bool err_ok(void);

#define LEX_MAX_TOKENS 16
#define LEX_KEY_MAX 32
#define LEX_VALUE_MAX 256

typedef struct {
    char key[LEX_KEY_MAX];
    char value[LEX_VALUE_MAX];
} LexToken;

typedef struct {
    char command[16];
    int count;
    LexToken tokens[LEX_MAX_TOKENS];
} LexParsed;

bool lex_is_int_text(const char *text);
bool lex_parse_int(const char *text, int64_t low, int64_t high, int64_t *out);
bool lex_parse_line(const char *line, LexParsed *parsed);
bool lex_require_keys(const LexParsed *parsed, const char **required,
                      int required_count, const char **optional,
                      int optional_count);
const char *lex_get(const LexParsed *parsed, const char *key);
bool lex_int_field(const LexParsed *parsed, const char *key, int64_t low,
                   int64_t high, int64_t *out);

extern const char *const STATUS_WEAK;
extern const char *const STATUS_FAIR;
extern const char *const STATUS_STRONG;
extern const char *const STATUS_EXPIRED;
#define DOM_MAX_LENGTH 255
#define DOM_MAX_AGE 36500

typedef struct {
    char ident[33];
    char service[25];
    int64_t upper;
    int64_t lower;
    int64_t digits;
    int64_t symbols;
    int64_t age;
    int64_t score;
    const char *status;
    int64_t version;
    bool active;
} Record;

bool dom_valid_label(const char *text, size_t limit);
int64_t dom_strength_score(int64_t length, int64_t upper, int64_t lower,
                           int64_t digits, int64_t symbols, int64_t age);
const char *dom_derive_status(int64_t score, int64_t age);
bool dom_build_record(const char *ident, const char *service, int64_t upper,
                      int64_t lower, int64_t digits, int64_t symbols,
                      int64_t age, int64_t version, Record *out);
bool dom_policy_ok(const Record *record);

typedef struct {
    Record *rows;
    size_t len;
    size_t cap;
} Registry;

void reg_init(Registry *reg);
void reg_free(Registry *reg);
Record *reg_get_any(Registry *reg, const char *ident);
Record *reg_get_active(Registry *reg, const char *ident);
bool reg_has_active(Registry *reg, const char *ident);
bool reg_put(Registry *reg, const Record *record);
void reg_erase(Registry *reg, const char *ident);
Record *reg_active_rows(Registry *reg, int64_t *count_out);
int64_t reg_active_count(Registry *reg);
int64_t reg_service_count(Registry *reg);

typedef struct {
    char kind[16];
    char ident[33];
    bool had_previous;
    Record previous;
} JournalEntry;

typedef struct {
    JournalEntry *entries;
    size_t len;
    size_t cap;
} JournalLog;

void jrn_init(JournalLog *journal);
void jrn_free(JournalLog *journal);
bool jrn_capture(JournalLog *journal, const char *kind, const char *ident,
                 const Record *previous);
size_t jrn_size(const JournalLog *journal);
bool jrn_rollback(JournalLog *journal, Registry *registry, int64_t steps,
                  int64_t *done_out);

typedef struct {
    Registry *registry;
    JournalLog *journal;
} OperationEngine;

void ops_init(OperationEngine *engine, Registry *registry, JournalLog *journal);
bool ops_register(OperationEngine *engine, const LexParsed *parsed);
bool ops_update(OperationEngine *engine, const LexParsed *parsed);
bool ops_remove(OperationEngine *engine, const LexParsed *parsed);
bool ops_rollback(OperationEngine *engine, const LexParsed *parsed);

typedef struct {
    int64_t total;
    int64_t strong;
    int64_t fair;
    int64_t weak;
    int64_t expired;
    int64_t at_risk;
    int64_t mean;
    int64_t median;
    int64_t p90;
    int64_t services;
} AuditReport;

void met_format_record(const Record *row, char *buffer, size_t cap);
void met_format_rank(int64_t rank, const Record *row, char *buffer, size_t cap);
int64_t met_median(const int64_t *values, int64_t count);
int64_t met_percentile_nearest(const int64_t *values, int64_t count,
                               int64_t percent);
AuditReport met_compute_report(Registry *registry);
void met_render_report(Registry *registry);

bool srch_filter(Registry *registry, const LexParsed *parsed);
bool srch_leaderboard(Registry *registry, const LexParsed *parsed);

#endif

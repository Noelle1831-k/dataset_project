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

#define MAX_LINE 512
#define MAX_ID_LEN 12
#define MAX_TOKEN_LEN 16
#define INT_MAG_LIMIT 999999
#define MAX_MATCHES 200
#define JOURNAL_CAPACITY 128
#define MAX_TOKENS 24
#define MAX_PAIRS 24
#define MAX_RESULT_LINES 220
#define MAX_RESULT_LEN 200
#define MAX_SPORTS 32

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef enum {
    FIELD_GOALS = 0,
    FIELD_ASSISTS,
    FIELD_MINUTES,
    FIELD_COUNT
} FieldId;

typedef enum {
    SORT_SCORE = 0,
    SORT_GOALS,
    SORT_ASSISTS,
    SORT_MINUTES,
    SORT_ID,
    SORT_SPORT
} SortKey;

typedef enum {
    ORDER_ASC = 0,
    ORDER_DESC
} SortOrder;

typedef enum {
    FILTER_ALL = 0,
    FILTER_PENDING,
    FILTER_RECORDED
} StatusFilter;

typedef struct {
    char id[MAX_ID_LEN + 1];
    char sport[MAX_TOKEN_LEN + 1];
    char home[MAX_TOKEN_LEN + 1];
    char away[MAX_TOKEN_LEN + 1];
    bool recorded;
    int64_t goals;
    int64_t assists;
    int64_t minutes;
} Match;

typedef struct {
    char id[MAX_ID_LEN + 1];
    bool present;
    Match record;
} Snapshot;

typedef struct {
    Match items[MAX_MATCHES];
    size_t count;
    int64_t registrations;
    int64_t mutations;
} Registry;

typedef struct {
    Snapshot entries[JOURNAL_CAPACITY];
    size_t size;
    int64_t rollback_ops;
} Journal;

typedef struct {
    char key[24];
    char value[520];
} Pair;

typedef struct {
    bool ok;
    char error[32];
    Pair items[MAX_PAIRS];
    int count;
} Pairs;

typedef struct {
    bool ok;
    char error[32];
    char tokens[MAX_TOKENS][520];
    int count;
} ParsedLine;

typedef struct {
    bool ok;
    int count;
    char lines[MAX_RESULT_LINES][MAX_RESULT_LEN];
} Result;

typedef struct {
    bool has_sport;
    char sport[MAX_TOKEN_LEN + 1];
    StatusFilter status;
    SortKey sort;
    SortOrder order;
    bool has_min_goals;
    bool has_max_goals;
    bool has_min_score;
    bool has_max_score;
    int64_t min_goals;
    int64_t max_goals;
    int64_t min_score;
    int64_t max_score;
    int64_t limit;
} Query;

typedef struct {
    int64_t scores[MAX_MATCHES];
    int count;
    int64_t total;
    int64_t mean;
    int64_t median;
    int64_t p90;
    int64_t maximum;
    int64_t minimum;
    int64_t outliers;
} MetStats;

void res_reset(Result *out);
void res_error(Result *out, const char *code);
void res_line(Result *out, const char *fmt, ...);

void lex_tokenize(const char *line, ParsedLine *out);
void lex_parse_pairs(const ParsedLine *line, Pairs *out);
bool lex_decode_int(const char *text, int64_t *out);
bool lex_valid_id(const char *text);
bool lex_valid_word(const char *text);
void lex_normalize_id(const char *text, char *out, size_t cap);
void lex_normalize_word(const char *text, char *out, size_t cap);
void lex_command_of(const char *token, char *out, size_t cap);
const char *lex_reject_unknown(const Pairs *pairs, const char *const *allowed, int allowed_count);
const char *lex_pair(const Pairs *pairs, const char *key);

void dom_build(Match *match, const char *id, const char *sport,
               const char *home, const char *away);
bool dom_is_recorded(const Match *match);
int64_t dom_score(const Match *match);
const char *dom_status(const Match *match);
const char *dom_verdict(int64_t score, bool recorded);
int64_t dom_field_value(const Match *match, FieldId field);
int64_t dom_field_limit(FieldId field);
const char *dom_field_name(FieldId field);
void dom_apply(Match *match, FieldId field, int64_t value);
void dom_render_metric(const Match *match, FieldId field, char *out, size_t cap);
void dom_render_score(const Match *match, char *out, size_t cap);

StatusCode reg_add(Registry *reg, const Match *match);
Match *reg_get(Registry *reg, const char *id);
const Match *reg_get_const(const Registry *reg, const char *id);
bool reg_has(const Registry *reg, const char *id);
bool reg_remove(Registry *reg, const char *id);
int reg_count(const Registry *reg);
int reg_recorded_count(const Registry *reg);
int reg_pending_count(const Registry *reg);
int reg_ids(const Registry *reg, char out[][MAX_ID_LEN + 1]);
void reg_snapshot(const Registry *reg, const char *id, Snapshot *out);
void reg_restore(Registry *reg, const Snapshot *snapshot);

void jrn_push(Journal *jrn, const Snapshot *snapshot);
int jrn_size(const Journal *jrn);
void jrn_clear(Journal *jrn);
bool jrn_rollback(Journal *jrn, Registry *reg, int64_t n, const char **error);

void ops_register(Result *out, Registry *reg, Journal *jrn, const Pairs *pairs);
void ops_record(Result *out, Registry *reg, Journal *jrn, const Pairs *pairs);
void ops_update(Result *out, Registry *reg, Journal *jrn, const Pairs *pairs);
void ops_remove(Result *out, Registry *reg, Journal *jrn, const Pairs *pairs);

bool srch_parse_query(const Pairs *pairs, Query *query, const char **error);
bool srch_matches(const Match *match, const Query *query);
int srch_compare(const Match *left, const Match *right, const Query *query);
void srch_render_row(const Match *match, char *out, size_t cap);
void srch_run(Result *out, Registry *reg, Journal *jrn, const Pairs *pairs);

int64_t met_median(int64_t *values, int count);
int64_t met_p90(int64_t *values, int count);
void met_summary(const Registry *reg, MetStats *out);
void met_report_all(Result *out, const Registry *reg);
void met_report_match(Result *out, const Registry *reg, const Match *match);

void handle_rollback(Result *out, const ParsedLine *line, Registry *reg, Journal *jrn);
void handle_report(Result *out, const Pairs *pairs, const Registry *reg);
void execute(Result *out, const ParsedLine *line, Registry *reg, Journal *jrn);

#endif

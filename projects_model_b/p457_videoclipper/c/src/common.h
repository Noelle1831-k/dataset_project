#ifndef VIDEOCLIPPER_COMMON_H
#define VIDEOCLIPPER_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define VC_WORD_MAX 16
#define VC_WORD_BUF 17
#define VC_SORT_BUF 16
#define VC_LINE_MAX 512
#define VC_MAX_OUTPUT_LINES 112
#define VC_MAX_TOKENS 16
#define VC_TOKEN_MAX 128
#define VC_FILTER_LIMIT_MAX 100

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_RANGE,
    ST_NOT_FOUND,
    ST_EXISTS,
    ST_EMPTY
} StatusCode;

typedef struct {
    char id[VC_WORD_BUF];
    char source[VC_WORD_BUF];
    int64_t start_ms;
    int64_t end_ms;
    int priority;
    int64_t score_bp;
} Clip;

typedef struct {
    Clip *items;
    int size;
    int capacity;
} Registry;

typedef struct {
    Registry *snapshots;
    int count;
    int capacity;
} JournalLog;

typedef struct {
    Registry registry;
    JournalLog journal;
} OperationEngine;

typedef struct {
    int count;
    char values[VC_MAX_TOKENS][VC_TOKEN_MAX];
} LexLine;

typedef struct {
    char source[VC_WORD_BUF];
    int64_t min_len;
    int64_t max_len;
    char sort_key[VC_SORT_BUF];
    bool descending;
    int limit;
} FilterQuery;

typedef struct {
    int count;
    int64_t total_len;
    int64_t mean_len;
    int64_t median_len;
    int64_t p90_len;
    int64_t min_len;
    int64_t max_len;
    int64_t avg_score;
    int64_t long_clips;
} ReportSummary;

const char *dom_status_code(StatusCode status);
StatusCode dom_validate_fields(int64_t start_ms, int64_t end_ms,
                               int priority, int64_t score_bp);
StatusCode dom_make_clip(const char *id, const char *source,
                         int64_t start_ms, int64_t end_ms, int priority,
                         int64_t score_bp, Clip *out);
int64_t dom_length_ms(const Clip *clip);
bool dom_is_long(const Clip *clip);

void lex_split(const char *line, LexLine *out);
bool lex_i64(const char *token, int64_t *out);
bool lex_word(const char *token, char *out);
bool lex_sort_key(const char *token);
bool lex_order(const char *token);
bool lex_limit(const char *token, int *out);

void reg_init(Registry *registry);
void reg_free(Registry *registry);
int reg_size(const Registry *registry);
bool reg_has(const Registry *registry, const char *id);
Clip *reg_get(Registry *registry, const char *id);
const Clip *reg_get_const(const Registry *registry, const char *id);
bool reg_put(Registry *registry, const Clip *clip);
bool reg_remove(Registry *registry, const char *id);
bool reg_clone(Registry *destination, const Registry *source);
bool reg_restore(Registry *registry, const Registry *snapshot);

void jrn_init(JournalLog *journal);
void jrn_free(JournalLog *journal);
int jrn_revision(const JournalLog *journal);
bool jrn_commit(JournalLog *journal, const Registry *registry);
bool jrn_restore(JournalLog *journal, int64_t target, Registry *registry);

void ops_init(OperationEngine *engine);
void ops_free(OperationEngine *engine);
int ops_revision(const OperationEngine *engine);
int ops_register(OperationEngine *engine, const char *id, const char *source,
                 int64_t start_ms, int64_t end_ms, int priority,
                 int64_t score_bp, char (*lines)[VC_LINE_MAX], int line_cap);
int ops_update(OperationEngine *engine, const char *id, int64_t start_ms,
               int64_t end_ms, int priority, int64_t score_bp,
               char (*lines)[VC_LINE_MAX], int line_cap);
int ops_remove(OperationEngine *engine, const char *id,
               char (*lines)[VC_LINE_MAX], int line_cap);
int ops_rollback(OperationEngine *engine, int64_t target,
                 char (*lines)[VC_LINE_MAX], int line_cap);

bool srch_before(const Clip *left, const Clip *right, const char *sort_key,
                 bool descending);
int srch_select(const Registry *registry, const FilterQuery *query,
                Clip *rows, int row_cap, int *total);

void met_summarize(const Clip *clips, int count, ReportSummary *summary);
int met_report(const Clip *clips, int count,
               char (*lines)[VC_LINE_MAX], int line_cap);
int met_filter(const Clip *rows, int shown, int total,
               char (*lines)[VC_LINE_MAX], int line_cap);
int met_inspect(const Clip *clip, int revision,
                char (*lines)[VC_LINE_MAX], int line_cap);

#endif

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
#include <errno.h>

#define LEX_MAX_TOKENS 16
#define LEX_TOKEN_MAX 32
#define DOM_ID_MAX 16
#define DOM_OWNER_MAX 12
#define DOM_STATUS_MAX 8
#define REG_MAX_ITEMS 512
#define JRN_MAX_ENTRIES 2040
#define OUT_MAX_LINES 208
#define OUT_LINE_MAX 160

#define DOM_MIN_LINES 0
#define DOM_MAX_LINES 200000
#define DOM_MIN_PRIORITY 1
#define DOM_MAX_PRIORITY 5
#define DOM_MAX_CONFLICTS 1000
#define MAX_TOP_VALUE 200
#define MAX_STEPS_VALUE 20000

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_RANGE,
    ST_DUP,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_POLICY,
    ST_BAD_STATUS,
    ST_SYNTAX,
    ST_UNKNOWN
} StatusCode;

typedef struct {
    char id[DOM_ID_MAX + 1];
    char owner[DOM_OWNER_MAX + 1];
    int64_t lines;
    int64_t priority;
    int64_t reviewed;
    int64_t conflicts;
    int64_t rev;
    char status[DOM_STATUS_MAX + 1];
} Workspace;

typedef struct {
    char key[16];
    char value[LEX_TOKEN_MAX];
} KeyValue;

typedef struct {
    KeyValue items[LEX_MAX_TOKENS];
    int count;
} PairList;

typedef struct {
    char items[LEX_MAX_TOKENS][LEX_TOKEN_MAX];
    int count;
} TokenList;

typedef struct {
    Workspace items[REG_MAX_ITEMS];
    int count;
} Registry;

typedef struct {
    char op[12];
    char eid[DOM_ID_MAX + 1];
    bool has_prev;
    Workspace prev;
} JournalEntry;

typedef struct {
    JournalEntry items[JRN_MAX_ENTRIES];
    int count;
} Journal;

typedef struct {
    Registry reg;
    Journal jrn;
} Engine;

typedef struct {
    char text[OUT_MAX_LINES][OUT_LINE_MAX];
    int count;
} OutLines;

StatusCode lex_tokenize(const char *line, TokenList *out);
StatusCode lex_command(const TokenList *tokens, char *out, size_t out_size);
StatusCode lex_pairs(const TokenList *tokens, const char *const *allowed, int allowed_count,
                     PairList *out);
const char *lex_value(const PairList *pairs, const char *key);
bool lex_has(const PairList *pairs, const char *key);
StatusCode lex_int(const char *raw, int64_t minimum, int64_t maximum, int64_t *out);
StatusCode lex_ident(const char *raw, size_t max_len, char *out);
const char *lex_status_name(StatusCode code);

StatusCode dom_build(const char *id, const char *owner, int64_t lines, int64_t priority,
                     Workspace *out);
int64_t dom_coverage_bp(const Workspace *workspace);
StatusCode dom_apply_review(const Workspace *workspace, int64_t amount, Workspace *out);
StatusCode dom_apply_conflict(const Workspace *workspace, int64_t delta, Workspace *out);
bool dom_mergeable(const Workspace *workspace);

void reg_init(Registry *registry);
bool reg_has(const Registry *registry, const char *id);
Workspace *reg_find(Registry *registry, const char *id);
StatusCode reg_add(Registry *registry, const Workspace *workspace);
void reg_put(Registry *registry, const Workspace *workspace);
void reg_remove(Registry *registry, const char *id);
void reg_sorted(const Registry *registry, Workspace *out, int *out_count);
int64_t reg_total_lines(const Registry *registry);
void reg_status_counts(const Registry *registry, int *open_count, int *review_count,
                       int *merged_count);

void jrn_init(Journal *journal);
void jrn_record(Journal *journal, const char *op, const char *eid, const Workspace *prev);
bool jrn_pop(Journal *journal, JournalEntry *out);
int jrn_size(const Journal *journal);
const char *jrn_last_op(const Journal *journal);

const Workspace *ops_lookup(Engine *engine, const char *id, StatusCode *status);
StatusCode ops_create(Engine *engine, const char *id, const char *owner, int64_t lines,
                      int64_t priority, Workspace *out);
StatusCode ops_review(Engine *engine, const char *id, int64_t amount, Workspace *out);
StatusCode ops_conflict(Engine *engine, const char *id, int64_t delta, Workspace *out);
StatusCode ops_merge(Engine *engine, const char *id, Workspace *out);
StatusCode ops_rollback(Engine *engine, int64_t steps, int64_t *restored);

StatusCode srch_status_filter(const char *raw, char *out, size_t out_size);
int64_t met_score(const Workspace *workspace);
int64_t met_mean(const Workspace *items, int count);
int64_t met_median_lines(const Workspace *items, int count);
int64_t met_percentile(const Workspace *items, int count, int64_t percent);
void met_detail(const Workspace *workspace, char *buffer, size_t size);
void met_result(const Workspace *items, int count, char *buffer, size_t size);
void met_row(int rank, const Workspace *workspace, char *buffer, size_t size);
StatusCode srch_filter(const Registry *registry, int64_t min_score, const char *status_filter,
                       int64_t limit, OutLines *out);

void out_reset(OutLines *out);
bool out_push(OutLines *out, const char *text);

#endif

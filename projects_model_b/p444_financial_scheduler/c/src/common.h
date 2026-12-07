#ifndef FINANCIAL_SCHEDULER_COMMON_H
#define FINANCIAL_SCHEDULER_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define LEX_LINE_MAX 512
#define LEX_MAX_TOKENS 16
#define LEX_MAX_TOKEN 512
#define LEX_MAX_PAIRS 16

#define DOM_ID_MAX 16
#define DOM_NAME_MAX 24
#define DOM_KIND_MAX 8
#define DOM_CYCLE_MAX 8
#define DOM_STATUS_MAX 10

#define REG_MAX_ENTRIES 256
#define JRN_INITIAL_CAP 16

#define SRCH_MAX_LIMIT 256
#define SRCH_MAX_TOP 50

#define MET_BUDGET_MAX 1000000000000LL
#define MET_RATIO_TIGHT 9000

#define OUT_MAX_LINES 512
#define OUT_LINE_MAX 256

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_DUP,
    ST_RANGE,
    ST_SYNTAX,
    ST_TYPE,
    ST_CMD
} StatusCode;

typedef struct {
    char id[DOM_ID_MAX + 1];
    char kind[DOM_KIND_MAX];
    char name[DOM_NAME_MAX + 1];
    int64_t amount;
    int day;
    char cycle[DOM_CYCLE_MAX];
    int month;
    char status[DOM_STATUS_MAX];
} Entry;

typedef struct {
    char key[LEX_MAX_TOKEN];
    char value[LEX_MAX_TOKEN];
} Pair;

typedef struct {
    Pair items[LEX_MAX_PAIRS];
    int count;
} Pairs;

typedef struct {
    char items[LEX_MAX_TOKENS][LEX_MAX_TOKEN];
    int count;
} Tokens;

typedef struct {
    char lines[OUT_MAX_LINES][OUT_LINE_MAX];
    int count;
} LineBuf;

typedef struct {
    Entry items[REG_MAX_ENTRIES];
    int count;
} Registry;

typedef struct {
    Registry state;
    char operation[16];
    char entry_id[DOM_ID_MAX + 1];
} JournalRecord;

typedef struct {
    JournalRecord *records;
    int count;
    int capacity;
} Journal;

typedef struct {
    char kind[DOM_KIND_MAX];
    char cycle[DOM_CYCLE_MAX];
    char status[DOM_STATUS_MAX];
    int64_t min_amount;
    int64_t max_amount;
    char sort_key[16];
    char order[8];
    int64_t limit;
} FilterConfig;

typedef struct {
    int64_t income;
    int64_t expense;
    int64_t net;
    int64_t ratio;
    int64_t count;
    int64_t shortfall;
    char alert[16];
} ReportResult;

const char *st_code(StatusCode status);

StatusCode lex_tokenize(const char *line, Tokens *tokens);
StatusCode lex_split_pair(const char *token, Pair *pair);
StatusCode lex_collect_pairs(const Tokens *tokens, int start, Pairs *pairs);
StatusCode lex_decode_int(const char *text, int64_t *out);
bool lex_valid_id(const char *text);
bool lex_valid_name(const char *text);
bool lex_is_comment(const char *line);
bool pairs_has(const Pairs *pairs, const char *key);
const char *pairs_get(const Pairs *pairs, const char *key);
bool pairs_missing(const Pairs *pairs, const char *const *keys, int count);

StatusCode dom_check_fields(const Entry *entry);
StatusCode dom_build_entry(const Entry *candidate, Entry *out);
StatusCode dom_apply_patch(const Entry *entry, const char *field, const char *raw,
                           Entry *out);
bool dom_in_month_scope(const Entry *entry, int month);
void dom_render_entry(const Entry *entry, char *buffer, size_t capacity);

void reg_init(Registry *registry);
int reg_count(const Registry *registry);
const Entry *reg_find(const Registry *registry, const char *id);
StatusCode reg_add(Registry *registry, const Entry *entry);
StatusCode reg_replace(Registry *registry, const Entry *entry);
bool reg_remove(Registry *registry, const char *id);
void reg_snapshot(const Registry *registry, Registry *out);
void reg_restore(Registry *registry, const Registry *snapshot);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
StatusCode jrn_record(Journal *journal, const Registry *snapshot,
                      const char *operation, const char *entry_id);
int jrn_depth(const Journal *journal);
StatusCode jrn_target(Journal *journal, int64_t steps, Registry *out);

StatusCode ops_register(Registry *registry, Journal *journal, const Pairs *pairs,
                        char *line, size_t capacity);
StatusCode ops_update(Registry *registry, Journal *journal, const Pairs *pairs,
                      char *line, size_t capacity);
StatusCode ops_remove(Registry *registry, Journal *journal, const Pairs *pairs,
                      char *line, size_t capacity);
StatusCode ops_rollback(Registry *registry, Journal *journal, const Pairs *pairs,
                        char *line, size_t capacity);

StatusCode srch_parse_filter(const Pairs *pairs, FilterConfig *config);
bool srch_matches(const Entry *entry, const FilterConfig *config);
StatusCode srch_apply_filter(const Registry *registry, const Pairs *pairs,
                             LineBuf *out);
StatusCode srch_leaderboard(const Registry *registry, const Pairs *pairs,
                            LineBuf *out);

StatusCode met_parse_report(const Pairs *pairs, int64_t *month, int64_t *horizon,
                            int64_t *budget);
ReportResult met_project(const Registry *registry, int64_t month, int64_t horizon,
                         int64_t budget);
void met_render_report(const ReportResult *result, LineBuf *out);

void out_reset(LineBuf *out);
void out_add(LineBuf *out, const char *format, ...);

StatusCode handle_line(Registry *registry, Journal *journal, const char *line,
                       LineBuf *out, bool *stop);

#endif

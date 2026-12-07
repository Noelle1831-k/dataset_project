#ifndef QUICKSTUDY_COMMON_H
#define QUICKSTUDY_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define QS_MAX_WORDS 16
#define QS_WORD_MAX 128
#define QS_MAX_PAIRS 12
#define QS_KEY_MAX 32
#define QS_VALUE_MAX 64
#define QS_ID_MAX 32
#define QS_TITLE_MAX 48
#define QS_CATEGORY_MAX 20
#define QS_PAGES_MIN 1
#define QS_PAGES_MAX 5000
#define QS_RATING_MIN 0
#define QS_RATING_MAX 10000
#define QS_MINUTES_MIN 1
#define QS_MINUTES_MAX 1440
#define QS_REG_CAP 2048
#define QS_JOURNAL_MAX 4096

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_BAD_ARG,
    ST_BAD_CMD,
    ST_DUP,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_FULL
} StatusCode;

typedef struct {
    char sid[QS_ID_MAX + 1];
    char title[QS_TITLE_MAX + 1];
    char category[QS_CATEGORY_MAX + 1];
    int64_t pages;
    int64_t rating;
    int64_t minutes;
} Summary;

typedef struct {
    char key[QS_KEY_MAX + 1];
    char value[QS_VALUE_MAX + 1];
} Pair;

typedef struct {
    Pair items[QS_MAX_PAIRS];
    int count;
} PairList;

typedef struct {
    Summary items[QS_REG_CAP];
    int used;
    int64_t adds;
    int64_t updates;
    int64_t removes;
} Registry;

typedef struct {
    char op[8];
    Summary snapshot;
} JournalEntry;

typedef struct {
    JournalEntry entries[QS_JOURNAL_MAX];
    int depth;
    int64_t pushes;
    int64_t pops;
} JournalLog;

typedef struct {
    Registry registry;
    JournalLog journal;
} OperationEngine;

typedef struct {
    bool has_title;
    bool has_category;
    bool has_pages;
    bool has_rating;
    bool has_minutes;
    char title[QS_TITLE_MAX + 1];
    char category[QS_CATEGORY_MAX + 1];
    int64_t pages;
    int64_t rating;
    int64_t minutes;
} UpdateSpec;

typedef struct {
    StatusCode status;
    char sid[QS_ID_MAX + 1];
    char op[8];
} RollbackResult;

typedef struct {
    bool has_category;
    bool has_term;
    bool has_min_rating;
    bool has_max_rating;
    bool has_min_minutes;
    bool has_max_minutes;
    char category[QS_CATEGORY_MAX + 1];
    char term[25];
    int64_t min_rating;
    int64_t max_rating;
    int64_t min_minutes;
    int64_t max_minutes;
} Criteria;

typedef struct {
    int64_t count;
    int64_t pages;
    int64_t minutes;
    int64_t mean_rating;
    int64_t median_rating;
    int64_t min_rating;
    int64_t max_rating;
} ReportStats;

int lex_split_words(const char *line, char words[][QS_WORD_MAX], int max_words);
bool lex_parse_pairs(char words[][QS_WORD_MAX], int count, PairList *pairs);
bool lex_unknown_keys(const PairList *pairs, const char *const *allowed,
                      int allowed_count);
const char *lex_get(const PairList *pairs, const char *key);
bool lex_parse_uint(const char *text, int64_t *value);
bool lex_decode_uint(const PairList *pairs, const char *key,
                     int64_t low, int64_t high, int64_t *value);
void lex_upper(const char *src, char *dst, size_t cap);

const char *dom_status_text(StatusCode status);
bool dom_valid_word(const char *text, size_t limit, bool allow_punct);
bool dom_valid_id(const char *text);
void dom_copy_summary(Summary *dst, const Summary *src);

void reg_init(Registry *reg);
bool reg_contains(const Registry *reg, const char *sid);
const Summary *reg_find(const Registry *reg, const char *sid);
bool reg_insert(Registry *reg, const Summary *summary);
bool reg_remove(Registry *reg, const char *sid);
int reg_count(const Registry *reg);
int reg_records(const Registry *reg, Summary *out, int cap);

void jrn_init(JournalLog *log);
bool jrn_push(JournalLog *log, const char *op, const Summary *snapshot);
bool jrn_pop(JournalLog *log, JournalEntry *out);
int jrn_depth(const JournalLog *log);

StatusCode ops_add(OperationEngine *engine, const Summary *summary);
StatusCode ops_update(OperationEngine *engine, const char *sid,
                      const UpdateSpec *spec);
StatusCode ops_remove(OperationEngine *engine, const char *sid);
RollbackResult ops_rollback(OperationEngine *engine);

bool srch_matches(const Summary *record, const Criteria *criteria);
int srch_order_compare(const Summary *left, const Summary *right);
int srch_filter(const Summary *records, int count, const Criteria *criteria,
                Summary *out, int cap);
int srch_leaderboard(const Summary *records, int count, int limit,
                     Summary *out, int cap);

ReportStats met_compute(const Summary *records, int count);
void met_row_text(const Summary *record, char *out, size_t cap);
void met_rank_text(int position, const Summary *record, char *out, size_t cap);
void met_report_text(const ReportStats *stats, char *out, size_t cap);

#endif

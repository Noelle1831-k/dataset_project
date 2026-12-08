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

#define LEX_MAX_TOKENS 16
#define LEX_MAX_FIELDS 8
#define LEX_TOKEN_MAX 96
#define LEX_KEY_MAX 16
#define LEX_INT_DIGITS 9

#define ID_LEN_MAX 24
#define TAG_LEN_MAX 12
#define TAGS_MAX 4
#define LANG_NAME_MAX 8
#define LANGS_TOTAL 8
#define SCORE_FLOOR 0
#define SCORE_CEIL 10000
#define SIZE_FLOOR 1
#define SIZE_CEIL 1000000
#define LIMIT_MAX 50
#define LIMIT_DEFAULT 10
#define ROLLBACK_MAX 4096
#define JOURNAL_MAX 4096
#define REGISTRY_MAX 600
#define OUT_MAX_LINES 80
#define OUT_LINE_MAX 200
#define LINE_MAX_CHARS 1024

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_EXISTS,
    ST_RANGE,
    ST_SYNTAX,
    ST_UNKNOWN
} StatusCode;

typedef struct {
    char tokens[LEX_MAX_TOKENS][LEX_TOKEN_MAX];
    int count;
} LexTokens;

typedef struct {
    char key[LEX_KEY_MAX];
    char value[LEX_TOKEN_MAX];
} LexField;

typedef struct {
    LexField items[LEX_MAX_FIELDS];
    int count;
} LexFields;

typedef struct {
    char id[ID_LEN_MAX + 1];
    char lang[LANG_NAME_MAX + 1];
    char tags[TAGS_MAX][TAG_LEN_MAX + 1];
    int tag_count;
    int64_t score;
    int64_t size;
    int64_t version;
    int used;
} Snippet;

typedef struct {
    Snippet items[REGISTRY_MAX];
    int count;
    char lang_names[LANGS_TOTAL][LANG_NAME_MAX + 1];
    int lang_counts[LANGS_TOTAL];
    int lang_total;
} Registry;

typedef struct {
    char kind[4];
    char id[ID_LEN_MAX + 1];
    int has_snapshot;
    Snippet snapshot;
} JournalEntry;

typedef struct {
    JournalEntry entries[JOURNAL_MAX];
    int count;
} JournalLog;

typedef struct {
    Registry reg;
    JournalLog journal;
} Engine;

typedef struct {
    char lines[OUT_MAX_LINES][OUT_LINE_MAX];
    int count;
} OutBuf;

typedef struct {
    char lang[LANG_NAME_MAX + 1];
    char tag[TAG_LEN_MAX + 1];
    int has_lang;
    int has_tag;
    int64_t low;
    int64_t high;
    char sort_key[8];
    char order[8];
    int limit;
} Query;

typedef struct {
    int64_t count;
    int64_t mean;
    int64_t median;
    int64_t p90;
    int64_t outliers;
} Stats;

/* lexer.c */
int lex_split(const char *line, LexTokens *out);
int lex_word(const char *text);
int lex_verb(const LexTokens *toks, char *verb, size_t cap);
int lex_pairs(const LexTokens *toks, LexFields *out);
const char *lex_get(const LexFields *fields, const char *key);
int lex_int(const char *text, int64_t low, int64_t high, int64_t *out);
int lex_keys(const LexFields *fields, const char *const *allowed, int nallowed,
             const char *const *required, int nrequired);
const char *lex_status_code(StatusCode status);

/* domain.c */
int dom_is_id(const char *value);
int dom_is_tag(const char *value);
int dom_is_lang(const char *value);
int dom_is_sort(const char *value);
int dom_is_order(const char *value);
int dom_parse_tags(const char *raw, Snippet *snip);
void dom_join_tags(const Snippet *snip, char *buf, size_t cap);
void dom_stamp(const Snippet *snip, char *buf, size_t cap);
void dom_rank_row(const Snippet *snip, char *buf, size_t cap);

/* registry.c */
void reg_init(Registry *reg);
int reg_fetch(const Registry *reg, const char *id, Snippet *out);
int reg_put(Registry *reg, const Snippet *snip);
int reg_remove(Registry *reg, const char *id);
int reg_count(const Registry *reg);

/* journal.c */
void jrn_init(JournalLog *log);
void jrn_record(JournalLog *log, const char *kind, const char *id, int has_snapshot,
                const Snippet *snapshot);
int jrn_depth(const JournalLog *log);
int jrn_empty(const JournalLog *log);
int jrn_pop(JournalLog *log, JournalEntry *out);

/* ops.c */
void ops_init(Engine *eng);
StatusCode ops_dispatch(Engine *eng, const char *verb, const LexFields *fields, OutBuf *out);

/* search.c */
int srch_matches(const Snippet *snip, const Query *query);
void srch_order(Snippet *rows, int n, const char *sort_key, const char *order);
void srch_filter(const Registry *reg, const Query *query, OutBuf *out);
void srch_leaderboard(const Registry *reg, int top, OutBuf *out);

/* metrics.c */
void met_emit(OutBuf *out, const char *fmt, ...);
Stats met_evaluate(const int64_t *scores, int n);
void met_report(const Registry *reg, OutBuf *out);

#endif

#ifndef NOTEARCHIVER_COMMON_H
#define NOTEARCHIVER_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define NA_MAX_WORDS 1000000LL
#define NA_MAX_TAGS 8
#define NA_TAG_LEN 16
#define NA_MAX_IDENT 24
#define NA_MAX_LIMIT 500
#define NA_MUTATION_LIMIT 1000
#define NA_MAX_PAIRS 16
#define NA_MAX_VALUE 160
#define NA_LINE_MAX 1024
#define NA_MAX_NOTES 2048
#define NA_MAX_JOURNAL 4096

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_BAD_KEY,
    ST_DUPLICATE,
    ST_BAD_STATE,
    ST_RANGE
} StatusCode;

typedef struct {
    char verb[NA_MAX_IDENT + 1];
    char keys[NA_MAX_PAIRS][NA_MAX_IDENT + 1];
    char values[NA_MAX_PAIRS][NA_MAX_VALUE];
    int count;
} Request;

typedef struct {
    char nid[NA_MAX_IDENT + 1];
    char book[NA_MAX_IDENT + 1];
    char title[NA_MAX_IDENT + 1];
    int64_t words;
    char status[16];
    char tags[NA_MAX_TAGS][NA_TAG_LEN + 1];
    int tag_count;
    int64_t rev;
} Note;

typedef struct {
    Note notes[NA_MAX_NOTES];
    char order[NA_MAX_NOTES][NA_MAX_IDENT + 1];
    int count;
    int order_count;
} Registry;

typedef struct {
    bool had_before;
    Note before;
    char nid[NA_MAX_IDENT + 1];
} JournalEntry;

typedef struct {
    JournalEntry entries[NA_MAX_JOURNAL];
    int count;
} Journal;

typedef struct {
    bool has_book;
    char book[NA_MAX_IDENT + 1];
    bool has_status;
    char status[16];
    char tags[NA_MAX_TAGS][NA_TAG_LEN + 1];
    int tag_count;
    int64_t min_words;
    int64_t max_words;
    int limit;
} Query;

const char *lex_status_text(StatusCode code);
bool lex_valid_ident(const char *text);
bool lex_decode_int(const char *text, int64_t low, int64_t high, int64_t *out);
bool lex_decode_tags(const char *text, char (*tags)[NA_TAG_LEN + 1], int *count);
StatusCode lex_parse_line(const char *line, Request *request);
bool lex_has(const Request *request, const char *key);
const char *lex_find(const Request *request, const char *key);

void dom_build(Note *note, const char *nid, const char *book, const char *title,
               int64_t words, const char (*tags)[NA_TAG_LEN + 1], int tag_count);
void dom_clone(Note *dst, const Note *src);
void dom_tag_text(const Note *note, char *out, size_t cap);
void dom_note_line(const Note *note, char *out, size_t cap);
bool dom_status_of(const char *text, char *out);

Registry *reg_create(void);
void reg_destroy(Registry *reg);
bool reg_add(Registry *reg, const Note *note);
void reg_put(Registry *reg, const Note *note);
bool reg_drop(Registry *reg, const char *nid);
Note *reg_get(Registry *reg, const char *nid);
bool reg_has(const Registry *reg, const char *nid);
int reg_size(const Registry *reg);
int reg_all(Registry *reg, Note *out, int cap);

Journal *jrn_create(void);
void jrn_destroy(Journal *journal);
void jrn_record(Journal *journal, const Note *before, const Note *after);
int jrn_size(const Journal *journal);
int jrn_undo(Journal *journal, int count, Registry *reg);

StatusCode ops_register(Registry *reg, Journal *journal, const Request *request,
                        char *out, size_t cap);
StatusCode ops_update(Registry *reg, Journal *journal, const Request *request,
                      char *out, size_t cap);
StatusCode ops_archive(Registry *reg, Journal *journal, const Request *request,
                       char *out, size_t cap);
StatusCode ops_restore(Registry *reg, Journal *journal, const Request *request,
                       char *out, size_t cap);
StatusCode ops_rollback(Registry *reg, Journal *journal, const Request *request,
                        char *out, size_t cap);

void srch_query_default(Query *query);
bool srch_matches(const Note *note, const Query *query);
int srch_scan(Registry *reg, const Query *query, Note *out, int cap);
void srch_order(Note *notes, int count, const char *sort_key, bool descending);
int srch_rank(const Note *notes, int count, int k, Note *out);

int64_t met_mean(const int64_t *values, int count);
int64_t met_median(const int64_t *values, int count);
int64_t met_percentile(const int64_t *values, int count, int pct);
void met_summarize(const Note *notes, int count, int64_t *mean,
                   int64_t *median, int64_t *p90);
void met_header(char *out, size_t cap, const char *label, const char *const keys[],
                const int64_t *values, int count);

int run_cli(FILE *in);

#endif

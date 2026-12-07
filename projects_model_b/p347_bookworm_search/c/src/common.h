#ifndef COMMON_H
#define COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>
#include <stdarg.h>

#define LEX_MAX_TOKENS 64
#define BOOK_MAX_KEYWORDS 12
#define KEYWORD_MAX_LEN 40
#define BOOK_CAPACITY 1024
#define GENRE_MAX_ENTRIES 64
#define LINE_MAX_LEN 1024
#define RENDER_MAX_LEN 768

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_DUPLICATE,
    ST_EMPTY,
    ST_RANGE,
    ST_UNKNOWN_CMD
} StatusCode;

const char *st_code(StatusCode code);

typedef struct {
    char bid[65];
    char title[121];
    char author[121];
    int64_t year;
    char genre[41];
    char keywords[BOOK_MAX_KEYWORDS][KEYWORD_MAX_LEN + 1];
    int keyword_count;
    int64_t rating;
    int64_t pages;
    char status[16];
} Book;

typedef struct {
    char *items[LEX_MAX_TOKENS];
    int count;
} TokenList;

void lex_trim(char *text);
void lex_lower(char *text);
bool lex_split_command(char *line, char **verb, char **tail);
int lex_split_ws(char *text, TokenList *out);
int lex_split_pipe(char *text, TokenList *out);
StatusCode lex_i64(const char *text, int64_t low, int64_t high, int64_t *out);
bool lex_valid_id(const char *text);
int lex_keywords(const char *text, Book *book);
bool lex_kv(char *token, char **key, char **value);
bool lex_in_list(const char *value, const char *const *list, int count);

typedef struct {
    char **lines;
    size_t len;
    size_t cap;
} LineBuf;

void lines_init(LineBuf *buf);
bool lines_push(LineBuf *buf, const char *text);
void lines_pushf(LineBuf *buf, const char *fmt, ...);
void lines_free(LineBuf *buf);

StatusCode dom_book_from_fields(const TokenList *fields, Book *out);
StatusCode dom_check_patch_keys(TokenList *tokens);
StatusCode dom_apply_patch(Book *book, TokenList *tokens);
void dom_render(const Book *book, char *out, size_t cap);

typedef struct {
    char genre[41];
    int64_t count;
} GenreCount;

typedef struct {
    Book *books;
    size_t len;
    size_t cap;
    GenreCount genres[GENRE_MAX_ENTRIES];
    int genre_len;
} Registry;

void reg_init(Registry *reg);
void reg_free(Registry *reg);
StatusCode reg_add(Registry *reg, const Book *book);
const Book *reg_find(const Registry *reg, const char *bid);
StatusCode reg_require(const Registry *reg, const char *bid, Book *out);
StatusCode reg_replace(Registry *reg, const Book *book);
StatusCode reg_remove(Registry *reg, const char *bid, Book *out);
size_t reg_count(const Registry *reg);
const Book *reg_at(const Registry *reg, size_t index);
int64_t reg_genre_count(const Registry *reg, const char *genre);

typedef struct {
    int64_t seq;
    char op[16];
    char bid[65];
    bool has_before;
    Book before;
} JournalEntry;

typedef struct {
    JournalEntry *entries;
    size_t len;
    size_t cap;
    int64_t seq;
} Journal;

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
int64_t jrn_record(Journal *journal, const char *op, const char *bid, const Book *before);
size_t jrn_pending(const Journal *journal);
StatusCode jrn_replay(Journal *journal, Registry *reg, int64_t steps, int64_t *applied, LineBuf *out);

StatusCode ops_register(Registry *reg, Journal *journal, const Book *book, char *reply, size_t cap);
StatusCode ops_update(Registry *reg, Journal *journal, const char *bid, TokenList *tokens,
                      char *reply, size_t cap);
StatusCode ops_remove(Registry *reg, Journal *journal, const char *bid, char *reply, size_t cap);
StatusCode ops_rollback(Registry *reg, Journal *journal, int64_t steps, LineBuf *out);

typedef struct {
    bool has_q;
    bool has_genre;
    bool has_status;
    bool has_year_min;
    bool has_year_max;
    bool has_rating_min;
    bool has_rating_max;
    bool has_pages_min;
    bool has_pages_max;
    char q[121];
    char genre[41];
    char status[16];
    int64_t year_min;
    int64_t year_max;
    int64_t rating_min;
    int64_t rating_max;
    int64_t pages_min;
    int64_t pages_max;
    char sort[24];
    int64_t limit;
} Query;

StatusCode srch_parse_query(TokenList *tokens, Query *query);
bool srch_matches(const Book *book, const Query *query);
StatusCode srch_run(Registry *reg, TokenList *tokens, LineBuf *out);
StatusCode srch_leaderboard(Registry *reg, TokenList *tokens, LineBuf *out);

StatusCode met_report(const Registry *reg, TokenList *tokens, LineBuf *out);
StatusCode met_evaluate(const Book *books, size_t count, int64_t *count_out, int64_t *mean_out,
                        int64_t *median_out, int64_t *p90_out, int64_t *outliers_out,
                        int64_t *pages_out, char *top_genre, size_t cap, int64_t *top_hits);

#endif /* COMMON_H */

#ifndef QUICKSEARCH_COMMON_H
#define QUICKSEARCH_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define REG_MAX_BOOKS 512
#define SPLIT_MAX_TOKENS 16
#define PAIR_MAX_COUNT 12
#define MAX_KEY_LEN 16
#define MAX_VALUE_LEN 64
#define MAX_TITLE_LEN 48
#define MAX_AUTHOR_LEN 32
#define MAX_GENRE_LEN 20
#define INT_TEXT_LIMIT 10

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_RANGE,
    ST_SYNTAX,
    ST_DUPLICATE,
    ST_UNKNOWN,
    ST_MEMORY
} StatusCode;

typedef struct {
    bool blank;
    char command[16];
    char *args[SPLIT_MAX_TOKENS];
    int argc;
} SplitLine;

typedef struct {
    char key[MAX_KEY_LEN + 1];
    char value[MAX_VALUE_LEN + 1];
} Pair;

typedef struct {
    int64_t id;
    char title[MAX_TITLE_LEN + 1];
    char author[MAX_AUTHOR_LEN + 1];
    int64_t year;
    char genre[MAX_GENRE_LEN + 1];
    int64_t words;
    int64_t rating;
} Book;

typedef struct {
    Book books[REG_MAX_BOOKS];
    int count;
} Registry;

typedef struct {
    Book *books;
    int count;
} Snapshot;

typedef struct {
    Snapshot *items;
    int count;
    int capacity;
} Journal;

typedef struct {
    Registry *registry;
    Journal *journal;
} OpEngine;

typedef struct {
    char query[MAX_VALUE_LEN + 1];
    int limit;
} SearchSpec;

typedef struct {
    Book book;
    int64_t score;
} RankedBook;

typedef struct {
    bool has_genre;
    char genre[MAX_GENRE_LEN + 1];
    bool has_year_min;
    int64_t year_min;
    bool has_year_max;
    int64_t year_max;
    bool has_min_words;
    int64_t min_words;
    bool has_max_words;
    int64_t max_words;
    bool has_min_rating;
    int64_t min_rating;
    char sort[16];
    char order[8];
    int limit;
} FilterSpec;

typedef struct {
    int64_t count;
    int64_t mean_rating;
    int64_t median_year;
    int64_t p90_words;
    int64_t spread;
} Stats;

const char *st_name(StatusCode status);
void lex_parse_line(char *raw, SplitLine *line);
bool lex_valid_text(const char *value, size_t limit);
bool lex_decode_pairs(char *const *tokens, int count, Pair *pairs, int *pair_count,
                      StatusCode *status);
bool lex_decode_int(const char *text, int64_t low, int64_t high,
                    int64_t *value, StatusCode *status);
int lex_pair_find(const Pair *pairs, int count, const char *key);
void lex_lower(const char *source, char *target, size_t capacity);

bool dom_build_book(const Pair *pairs, int count, Book *book, StatusCode *status);
bool dom_update_book(const Book *book, const Pair *pairs, int count,
                     Book *result, StatusCode *status);
bool dom_valid_sort(const char *value);
bool dom_valid_order(const char *value);

void reg_init(Registry *registry);
bool reg_add(Registry *registry, const Book *book);
bool reg_contains(const Registry *registry, int64_t book_id);
const Book *reg_get(const Registry *registry, int64_t book_id);
bool reg_replace(Registry *registry, const Book *book);
bool reg_remove(Registry *registry, int64_t book_id);
const Book *reg_data(const Registry *registry);
int reg_count(const Registry *registry);
void reg_restore(Registry *registry, const Book *books, int count);

void jrn_init(Journal *journal);
bool jrn_record(Journal *journal, const Registry *registry);
int jrn_depth(const Journal *journal);
bool jrn_rollback(Journal *journal, Registry *registry, int64_t steps);
void jrn_destroy(Journal *journal);

StatusCode ops_register(OpEngine *engine, const Pair *pairs, int count,
                        char *success, size_t capacity);
StatusCode ops_update(OpEngine *engine, const Pair *pairs, int count,
                      char *success, size_t capacity);
StatusCode ops_remove(OpEngine *engine, const Pair *pairs, int count,
                      char *success, size_t capacity);
StatusCode ops_rollback(OpEngine *engine, const Pair *pairs, int count,
                        char *success, size_t capacity);

StatusCode srch_parse_search(const Pair *pairs, int count, SearchSpec *spec);
int srch_search(const Book *books, int count, const SearchSpec *spec,
                RankedBook *output);
StatusCode srch_parse_filter(const Pair *pairs, int count, FilterSpec *spec);
int srch_filter(const Book *books, int count, const FilterSpec *spec,
                Book *output);

void met_evaluate(const Book *books, int count, Stats *stats);
void met_render_book(char *buffer, size_t capacity, const Book *book,
                     int64_t score);
void met_render_stats(char *buffer, size_t capacity, const Stats *stats);
void met_render_header(char *buffer, size_t capacity, const char *kind,
                       int64_t count);

#endif

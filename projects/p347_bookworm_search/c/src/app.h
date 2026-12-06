#ifndef BOOKWORM_APP_H
#define BOOKWORM_APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 2000
#define MAX_ID_LEN 24
#define MAX_TEXT_LEN 40
#define MAX_TAGS 4
#define MAX_TAG_LEN 16
#define HISTORY_LIMIT 500
#define MAX_LINE_LEN 1024
#define MAX_FIELDS 8
#define MAX_FIELD_LEN 256

#define OK 0
#define BAD_TYPE 1
#define BAD_RANGE 2
#define BAD_TAG 3

#define ERR_SYNTAX "ERR SYNTAX"
#define ERR_ARG_COUNT "ERR ARG_COUNT"
#define ERR_BAD_ID "ERR BAD_ID"
#define ERR_BAD_FIELD "ERR BAD_FIELD"
#define ERR_BAD_VALUE "ERR BAD_VALUE"
#define ERR_BAD_MODE "ERR BAD_MODE"
#define ERR_BAD_RANGE "ERR BAD_RANGE"
#define ERR_DUP_ID "ERR DUP_ID"
#define ERR_NOT_FOUND "ERR NOT_FOUND"
#define ERR_LIMIT "ERR LIMIT"
#define ERR_EMPTY_HISTORY "ERR EMPTY_HISTORY"

typedef struct {
    char id[MAX_ID_LEN + 1];
    char title[MAX_TEXT_LEN + 1];
    char author[MAX_TEXT_LEN + 1];
    int year;
    int pages;
    int rating;
    char tags[MAX_TAGS][MAX_TAG_LEN + 1];
    int tag_count;
} Book;

typedef struct {
    Book books[MAX_BOOKS];
    int count;
    int capacity;
} Store;

typedef struct {
    int kind;
    char id[MAX_ID_LEN + 1];
    int has_old;
    Book old;
} Entry;

typedef struct {
    Entry entries[HISTORY_LIMIT];
    int count;
    int limit;
} History;

typedef struct {
    int ok;
    char command[16];
    char rest[MAX_LINE_LEN];
} Token;

typedef struct {
    int count;
    char items[MAX_FIELDS][MAX_FIELD_LEN];
} FieldList;

typedef struct {
    int code;
    int value;
} ParsedInt;

typedef struct {
    int code;
    char text[MAX_TEXT_LEN + 1];
    int number;
    char tags[MAX_TAGS][MAX_TAG_LEN + 1];
    int tag_count;
} FieldValue;

typedef struct {
    int ok;
    char error[32];
    char text[MAX_TEXT_LEN + 1];
} QueryParse;

typedef struct {
    int ok;
    char message[256];
} MutationResult;

typedef struct {
    int count;
    int total_pages;
    int avg_rating;
    int median_pages;
    int min_year;
    int max_year;
    char top_tag[MAX_TAG_LEN + 1];
} Stats;

void safe_copy(char *dst, size_t cap, const char *src);
void trim_inplace(char *text);
void lower_inplace(char *text);
int is_ascii_printable(const char *text);
int valid_id(const char *value);
int valid_text(const char *value);
int valid_tag(const char *value);
Token tokenize_line(const char *line);
int split_fields(const char *rest, int expected, FieldList *out);
ParsedInt parse_int(const char *value, int low, int high);
int parse_tags(const char *value, char tags[][MAX_TAG_LEN + 1], int *tag_count);
FieldValue parse_field(const char *field, const char *value);
QueryParse parse_query(const char *mode, const char *query);
const char *code_error(int code);

void store_init(Store *lib);
int store_count(const Store *lib);
int store_full(const Store *lib);
int store_find(const Store *lib, const char *id);
int store_has(const Store *lib, const char *id);
Book *store_get(Store *lib, const char *id);
int store_insert(Store *lib, const Book *book);
int store_drop(Store *lib, const char *id);
int store_reinsert(Store *lib, const Book *book);
void store_copy_all(const Store *lib, Book *out);
const char *tag_str(const Book *book, char *buf);

MutationResult add_book(Store *lib, History *hist, const char *rest);
MutationResult update_book(Store *lib, History *hist, const char *rest);
MutationResult delete_book(Store *lib, History *hist, const char *rest);

void history_init(History *hist);
void history_push(History *hist, int kind, const char *id, const Book *old, int has_old);
void history_record_add(History *hist, const Book *book);
void history_record_update(History *hist, const char *id, const Book *old_book);
void history_record_delete(History *hist, const Book *book);
int history_pop(History *hist, Entry *out);
MutationResult perform_undo(Store *lib, History *hist);

int match_text(const char *haystack, const char *needle);
int book_matches(const Book *book, const char *mode, const char *query);
int search_books(const Store *lib, const char *mode, const char *query, Book *out);
int filter_by_tag(const Store *lib, const char *tag, Book *out);
int select_tag(const Store *lib, const char *tag, Book *out);

int score_book(const Book *book);
int book_before(const Book *left, const Book *right);
void rank_books(Book *books, int count);
int top_books(const Book *books, int count, int limit, Book *out);

void format_book(const Book *book, char *out, size_t cap);
int median_pages(int *pages, int count);
void top_tag(const Book *books, int count, char *out, size_t cap);
Stats compute_stats(const Book *books, int count);
void format_stats(const Stats *stats, char *out, size_t cap);

#endif

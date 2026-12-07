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

#define BOOK_ID_MAX 24
#define BOOK_TEXT_MAX 40
#define BOOK_SHELF_MAX 16
#define BOOK_NOTE_MAX 32
#define YEAR_MIN 1000
#define YEAR_MAX 2100
#define RATING_MIN 0
#define RATING_MAX 5
#define FIELD_CAP 16
#define LINE_CAP 512

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_RANGE,
    ST_DUP,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef struct {
    char id[BOOK_ID_MAX + 1];
    char title[BOOK_TEXT_MAX + 1];
    char author[BOOK_TEXT_MAX + 1];
    char shelf[BOOK_SHELF_MAX + 1];
    char note[BOOK_NOTE_MAX + 1];
    int64_t year;
    int64_t rating;
} Book;

typedef struct {
    char **items;
    int count;
} TokenList;

typedef struct {
    char key[32];
    char value[96];
} Field;

typedef struct {
    Field items[FIELD_CAP];
    int count;
} FieldSet;

typedef struct {
    bool ok;
    const char *error;
    FieldSet fields;
} Decoded;

typedef struct {
    StatusCode status;
    int64_t value;
} NumResult;

typedef struct {
    Book *items;
    size_t count;
    size_t capacity;
} Registry;

typedef struct {
    char id[BOOK_ID_MAX + 1];
    bool had;
    Book previous;
} JournalEntry;

typedef struct {
    JournalEntry *items;
    size_t count;
    size_t capacity;
    size_t limit;
} Journal;

typedef struct {
    Registry *registry;
    Journal *journal;
    int64_t mutations;
} OperationEngine;

typedef struct {
    int64_t books;
    int64_t shelves;
    int64_t mutations;
    int64_t history;
} Counters;

typedef struct {
    char **rows;
    size_t count;
    size_t capacity;
    bool ok;
    const char *error;
} LineBuffer;

TokenList lex_tokenize(const char *line);
void lex_free_tokens(TokenList *tokens);
Decoded lex_parse_kv(const TokenList *tokens);
NumResult lex_parse_int(const char *text, int64_t low, int64_t high);
bool lex_valid_word(const char *value, size_t limit);

Field *fld_get(FieldSet *fields, const char *key);
const Field *fld_get_const(const FieldSet *fields, const char *key);

const char *dom_build_book(const FieldSet *fields, Book *book);
const char *dom_build_update(const Book *book, const FieldSet *fields, Book *changed);

Registry *reg_create(void);
void reg_free(Registry *registry);
Book *reg_find(Registry *registry, const char *id);
bool reg_contains(Registry *registry, const char *id);
bool reg_add(Registry *registry, const Book *book);
bool reg_remove(Registry *registry, const char *id);
void reg_restore(Registry *registry, const char *id, bool had, const Book *previous);
size_t reg_count(Registry *registry);
Book *reg_all(Registry *registry, size_t *count);
size_t reg_shelf_count(Registry *registry, const char *shelf);
size_t reg_distinct_shelves(Registry *registry);

Journal *jrn_create(size_t limit);
void jrn_free(Journal *journal);
void jrn_record(Journal *journal, const char *id, bool had, const Book *previous);
size_t jrn_depth(Journal *journal);
int jrn_rollback(Journal *journal, int64_t steps, Registry *registry);

OperationEngine *ops_create(Registry *registry, Journal *journal);
void ops_free(OperationEngine *engine);
void ops_register(OperationEngine *engine, const FieldSet *fields, char *out, size_t cap);
void ops_update(OperationEngine *engine, const FieldSet *fields, char *out, size_t cap);
void ops_remove(OperationEngine *engine, const FieldSet *fields, char *out, size_t cap);
Counters ops_counters(OperationEngine *engine);

void srch_format_book(const Book *book, char *out, size_t cap);
const char *srch_filter(Book *books, size_t count, const FieldSet *fields, LineBuffer *out);
const char *srch_leaderboard(Book *books, size_t count, const FieldSet *fields, LineBuffer *out);

const char *met_report(Registry *registry, Counters counters, LineBuffer *out);

void lb_init(LineBuffer *buffer);
bool lb_add(LineBuffer *buffer, const char *text);
bool lb_addf(LineBuffer *buffer, const char *format, ...);
void lb_free(LineBuffer *buffer);

#endif

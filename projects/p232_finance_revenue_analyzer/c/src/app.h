#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_MAGNITUDE 9000000000000000LL
#define MAX_SOURCES 2048
#define MAX_HISTORY 4096
#define MAX_ID_LEN 24
#define MAX_TOP 10000
#define MAX_TOKENS 8
#define CAT_LEN 16
#define KIND_LEN 12

typedef struct {
    char id[MAX_ID_LEN + 1];
    char category[CAT_LEN];
    long long target;
    long long total;
    long long count;
} Source;

typedef struct {
    char kind[KIND_LEN];
    char op[KIND_LEN];
    char id[MAX_ID_LEN + 1];
    char category[CAT_LEN];
    long long amount;
    long long count;
    long long target;
} UndoRec;

typedef struct {
    Source sources[MAX_SOURCES];
    int count;
    UndoRec history[MAX_HISTORY];
    int hist_count;
} Store;

typedef struct {
    char name[CAT_LEN];
    long long total;
    long long count;
} CatRow;

/* parser.c */
int split_line(char *line, char *tokens[], int max_tokens);
bool is_ascii_digit(char ch);
bool is_id_char(char ch);
bool valid_id(const char *text);
bool parse_integer(const char *text, long long *out);
bool parse_non_negative(const char *text, long long *out);
bool parse_positive(const char *text, long long *out);
bool valid_category(const char *text);
void command_of(const char *text, char *out, size_t cap);
void copy_text(char *dst, size_t cap, const char *src);

/* store.c */
void store_init(Store *st);
Source *store_find(Store *st, const char *id);
bool store_has(Store *st, const char *id);
bool store_create(Store *st, const char *id, const char *category);
bool store_remove(Store *st, const char *id);
int store_size(Store *st);
void store_push(Store *st, const UndoRec *rec);
bool store_pop(Store *st, UndoRec *out);

/* mutations.c */
const char *apply_source(Store *st, const char *id, const char *category, const char *target_text);
const char *apply_target(Store *st, const char *id, const char *target_text);
const char *apply_book(Store *st, const char *id, const char *amount_text);
const char *apply_unbook(Store *st, const char *id, const char *amount_text);

/* history.c */
bool history_undo(Store *st, char *op_out, char *id_out);

/* query.c */
int gather_sources(Store *st, const char *category, bool filtered, Source **out, int cap);
void list_lines(Store *st, const char *category, bool filtered);
void show_lines(Store *st, const char *id);
void filter_lines(Store *st, const char *category);

/* ranking.c */
void top_lines(Store *st, const char *count_text);

/* analytics.c */
void stats_lines(Store *st);
long long median_of(const long long *values, int n);

/* main.c */
void dispatch(Store *st, char *tokens[], int n);

#endif

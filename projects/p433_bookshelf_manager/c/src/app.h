#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 1024
#define MAX_SHELVES 64
#define MAX_HISTORY 64
#define NAME_LEN 25
#define TITLE_LEN 81
#define MAX_TOKENS 128

typedef struct {
    char id[NAME_LEN];
    char shelf[NAME_LEN];
    int rating;
    int pages;
    char title[TITLE_LEN];
    int active;
} Book;

typedef struct {
    char name[NAME_LEN];
    int capacity;
    int active;
} Shelf;

typedef struct {
    Book books[MAX_BOOKS];
    int book_count;
    Shelf shelves[MAX_SHELVES];
    int shelf_count;
} Store;

typedef struct {
    Store states[MAX_HISTORY];
    int head;
    int count;
} History;

int split_words(char *line, char **tokens, int max_tokens);
bool parse_uint(const char *text, int low, int high, int *out);
bool valid_name(const char *text);
bool join_from(char **tokens, int start, int count, char *out, int cap);

void store_init(Store *store);
Shelf *find_shelf(Store *store, const char *name);
Book *find_book(Store *store, const char *book_id);
int shelf_book_count(Store *store, const char *name);
int active_book_count(Store *store);

const char *create_shelf(Store *store, History *history, char **tokens, int count);
const char *add_book(Store *store, History *history, char **tokens, int count);
const char *update_book(Store *store, History *history, char **tokens, int count);
const char *remove_book(Store *store, History *history, char **tokens, int count);

void history_record(History *history, const Store *current);
bool history_undo(History *history, Store *current);

int query_collect(Store *store, const char *scope, int min_rating, int max_pages,
                  Book **out, int capacity);
void query_print(Book **books, int count);

void ranking_sort(Book **books, int count);
Book *ranking_top(Book **books, int count);

void analytics_format(Store *store, const char *scope, char *out, int capacity);

#endif

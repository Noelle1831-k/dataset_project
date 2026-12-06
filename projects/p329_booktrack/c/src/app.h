#ifndef APP_H
#define APP_H

#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>

typedef struct {
    char *id;
    char *title;
    char *genre;
    int total;
    int priority;
    int pages_read;
} Book;

typedef struct {
    Book *books;
    int count;
    int capacity;
    long long goal;
} Store;

typedef struct {
    Book *books;
    int count;
    long long goal;
} Snapshot;

typedef struct {
    Snapshot *snapshots;
    int count;
    int capacity;
    int limit;
} History;

typedef struct {
    char **items;
    int count;
    int capacity;
    char *buffer;
} Tokens;

typedef struct {
    char **lines;
    int count;
    int capacity;
    const char *error;
} Response;

char *string_duplicate(const char *text);
int string_equals_ci(const char *left, const char *right);
int split_line(const char *line, Tokens *tokens);
void tokens_free(Tokens *tokens);
const char *parse_int(const char *token, long long low, long long high,
                      long long *value);
int parse_word(const char *token);
const char *parse_status(const char *token);
const char *parse_field(const char *token);

void book_init(Book *book, const char *id, const char *title, int total,
               const char *genre, int priority);
void book_copy(Book *destination, const Book *source);
void book_free(Book *book);
int book_status(const Book *book);
const char *book_status_name(const Book *book);
long long book_progress_bps(const Book *book);

void store_init(Store *store);
void store_free(Store *store);
int store_add(Store *store, const Book *book);
Book *store_get(Store *store, const char *id);
int store_remove(Store *store, const char *id);
int store_count(const Store *store);
Snapshot store_snapshot(const Store *store);
void snapshot_free(Snapshot *snapshot);
void store_restore(Store *store, const Snapshot *snapshot);

void history_init(History *history, int limit);
void history_free(History *history);
void history_record(History *history, Snapshot snapshot);
int history_undo(History *history, Store *store);

void response_init(Response *response);
void response_add(Response *response, const char *text);
void response_free(Response *response);

void command_add(Store *store, History *history, const Tokens *tokens,
                 Response *response);
void command_log(Store *store, History *history, const Tokens *tokens,
                 Response *response);
void command_edit(Store *store, History *history, const Tokens *tokens,
                  Response *response);
void command_delete(Store *store, History *history, const Tokens *tokens,
                    Response *response);
void command_list(const Store *store, const Tokens *tokens, Response *response);
void command_stats(Store *store, History *history, const Tokens *tokens,
                   Response *response);
void command_undo(Store *store, History *history, Response *response);

void rank_books(Book **books, int count, int limit, Response *response);
bool is_better(const Book *left, const Book *right);
void run_analytics(Store *store, History *history, const Tokens *tokens,
                   Response *response);

#endif

#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 256
#define MAX_NOTES 16
#define MAX_ID 24
#define MAX_TITLE 48
#define MAX_CATEGORY 24
#define MAX_NOTE 48
#define MAX_ACTION 48
#define HISTORY_LIMIT 64
#define TOKEN_LIMIT 40

typedef struct {
    char ident[MAX_ID + 1];
    char title[MAX_TITLE + 1];
    char category[MAX_CATEGORY + 1];
    int year;
    int rating;
    int bookmark;
    int highlight;
    char notes[MAX_NOTES][MAX_NOTE + 1];
    int note_count;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int count;
    int capacity;
} Store;

typedef struct {
    char action[MAX_ACTION];
    Store *data;
} HistoryFrame;

typedef struct {
    int limit;
    int size;
    HistoryFrame frames[HISTORY_LIMIT];
} History;

int split_line(char *line, char **tokens, int max_tokens);
bool parse_integer(const char *text, int *value);
bool valid_id(const char *text);
bool valid_text(const char *text, int limit);
void lower_copy(const char *source, char *target, size_t capacity);
bool contains_text(const char *haystack, const char *needle);
bool in_range(int value, int low, int high);

void store_init(Store *store);
int store_count(const Store *store);
Item *store_find(Store *store, const char *ident);
bool store_exists(const Store *store, const char *ident);
bool store_insert(Store *store, const Item *item);
bool store_remove(Store *store, const char *ident);
int store_collect(Store *store, Item **out, int maximum);

void history_init(History *history);
bool history_record(History *history, const Store *store, const char *action);
bool history_undo(History *history, Store *store, char *action, size_t capacity);
int history_size(const History *history);
void history_clear(History *history);

const char *add_item(Store *store, History *history, char **args, int argc,
                     char *result, size_t capacity);
const char *edit_item(Store *store, History *history, char **args, int argc,
                      char *result, size_t capacity);
const char *delete_item(Store *store, History *history, char **args, int argc,
                        char *result, size_t capacity);

void run_search(Store *store, char **args, int argc);
void run_rank(Store *store, char **args, int argc);
void run_stats(Store *store, char **args, int argc);
int item_score(const Item *item);

#endif

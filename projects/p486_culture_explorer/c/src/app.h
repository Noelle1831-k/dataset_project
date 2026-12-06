#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ID 32
#define MAX_MEDIUM 8
#define MAX_CULTURE 40
#define MAX_ITEMS 4096
#define MAX_HISTORY 4096
#define MAX_TOKENS 16
#define TOKEN_MAX 64
#define MAX_LINE 1024
#define INT_LIMIT 1000000000

typedef struct {
    char id[MAX_ID];
    char medium[MAX_MEDIUM];
    char culture[MAX_CULTURE];
    int year;
    int score;
} Item;

typedef struct {
    Item *items[MAX_ITEMS];
    int size;
} Store;

typedef struct {
    int op;
    char id[MAX_ID];
    int old;
    Item rec;
} HistEntry;

typedef struct {
    HistEntry entries[MAX_HISTORY];
    int top;
} History;

int tokenize_line(const char *line, char out[][TOKEN_MAX], int max_tokens);
bool parse_integer(const char *tok, int *out);
bool is_word(const char *tok, size_t maxlen);
bool is_medium(const char *tok);
bool is_star(const char *tok);
bool valid_year(int v);
bool valid_score(int v);

void store_init(Store *st);
int store_size(const Store *st);
Item *store_get(Store *st, const char *wid);
bool store_has(const Store *st, const char *wid);
bool store_put(Store *st, const Item *rec);
bool store_remove(Store *st, const char *wid);
int store_sorted(const Store *st, Item *out[], int max_out);
int store_cultures(const Store *st);

void history_init(History *h);
void history_record(History *h, int op, const char *wid, int old, const Item *rec);
void history_undo(History *h, Store *st);

void cmd_add(Store *st, History *hist, char **args, int argc);
void cmd_update(Store *st, History *hist, char **args, int argc);
void cmd_delete(Store *st, History *hist, char **args, int argc);

void query_list(Store *st, const char *medium, const char *culture);
void ranking_show(Store *st, const char *medium, int k);
void analytics_stats(Store *st);

#endif

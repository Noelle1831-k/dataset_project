#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SNIPPETS 64
#define MAX_HISTORY 64
#define MAX_DESC_LEN 200
#define MAX_ID_LEN 12
#define MAX_TAG_LEN 10
#define MAX_LANG_LEN 6
#define MAX_TOKEN 320
#define MAX_TOKENS 64
#define MAX_LINE 2048
#define INT_LIMIT 1000000000

typedef struct {
    char id[MAX_ID_LEN + 1];
    char tag[MAX_TAG_LEN + 1];
    char lang[MAX_LANG_LEN + 1];
    int chars;
    int score;
    char desc[MAX_DESC_LEN + 1];
} Item;

typedef struct {
    Item items[MAX_SNIPPETS];
    int count;
} Store;

typedef struct {
    char op[8];
    char id[MAX_ID_LEN + 1];
    int has_before;
    Item before;
} HistEntry;

typedef struct {
    HistEntry entries[MAX_HISTORY];
    int count;
} History;

typedef struct {
    char words[MAX_TOKENS][MAX_TOKEN];
    int count;
} Tokens;

void tokenize_line(const char *line, Tokens *out);
int join_words(const Tokens *args, int start, char *out, int cap);
bool parse_int(const char *text, int *out);
bool valid_id(const char *text);
bool valid_tag(const char *text);
bool valid_lang(const char *text);
bool valid_text(const char *text, int max_len);
bool in_range(int value, int low, int high);

void store_init(Store *st);
int store_count(const Store *st);
int store_find(const Store *st, const char *sid);
Item *store_get(Store *st, const char *sid);
bool store_full(const Store *st);
void store_put(Store *st, const Item *item);
bool store_drop(Store *st, const char *sid);
int store_list(Store *st, const char *tag, Item *out, int max_out);

void op_add(Store *st, History *hist, const Tokens *args);
void op_upd(Store *st, History *hist, const Tokens *args);
void op_retag(Store *st, History *hist, const Tokens *args);
void op_del(Store *st, History *hist, const Tokens *args);

void hist_record(History *hist, const char *op, const char *sid, const Item *before);
void op_undo(Store *st, History *hist);

void op_get(Store *st, const Tokens *args);
int collect_tag(Store *st, const char *tag, Item *out);
void op_search(Store *st, const Tokens *args);

bool ranks_before(const Item *left, const Item *right);
void sort_items(Item *arr, int n);
void op_top(Store *st, const Tokens *args);

void op_stats(Store *st, const Tokens *args);
void op_wrap(Store *st, const Tokens *args);

#endif

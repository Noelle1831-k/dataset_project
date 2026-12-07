#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEM_NAME 24
#define MIN_CAPACITY 1
#define MAX_CAPACITY 100000
#define MAX_DEPTH 200
#define MAX_ITEMS 4000
#define MAX_TOKENS 12
#define MAX_LINE 512
#define ADD_KIND 1
#define UPDATE_KIND 2
#define DEL_KIND 3

#define ERR_SYNTAX "ERR SYNTAX"
#define ERR_ARG "ERR ARG"
#define ERR_NOINIT "ERR NOINIT"
#define ERR_NOTFOUND "ERR NOTFOUND"
#define ERR_CAPACITY "ERR CAPACITY"
#define ERR_NO_UNDO "ERR NO_UNDO"

typedef struct {
    int item_id;
    char name[32];
    int sets;
    int reps;
    int load;
} Item;

typedef struct {
    bool ready;
    char athlete[32];
    char sport[32];
    int capacity;
    int next_id;
    Item items[MAX_ITEMS];
    int count;
} Store;

typedef struct {
    int kind;
    int item_id;
    char name[32];
    int sets;
    int reps;
    int load;
} Action;

typedef struct {
    Action entries[MAX_DEPTH];
    int start;
    int count;
} History;

int tokenize(char *line, char **tokens, int max_tokens);
bool parse_int(const char *token, int *out);
bool parse_bounded(const char *token, int low, int high, int *out);
bool parse_id(const char *token, int *out);
bool parse_name(const char *token, int limit, char *out);
void upper_copy(char *dst, const char *src);
void print_err(const char *message);

void store_init(Store *store);
void store_reset(Store *store, const char *athlete, const char *sport, int capacity);
int store_index_of(const Store *store, int item_id);
void store_insert_item(Store *store, const Item *item);
Item store_remove_at(Store *store, int pos);
int store_used_cost(const Store *store);
int item_volume(const Item *item);
int item_tonnage(const Item *item);
int item_cost(const Item *item);

void add_item(Store *store, History *history, const char *name, int sets, int reps, int load);
void update_item(Store *store, History *history, int item_id, int sets, int reps, int load);
void delete_item(Store *store, History *history, int item_id);

void history_init(History *history);
void history_clear(History *history);
void history_record(History *history, int kind, int item_id, const char *name, int sets, int reps, int load);
void history_undo(Store *store, History *history);

int collect_matches(const Store *store, int min_cost, Item *out);
void print_list(const Store *store, int min_cost);

bool rank_better(const Item *a, const Item *b);
void print_top(const Store *store, int limit);

int total_volume(const Store *store);
int total_tonnage(const Store *store);
int max_tonnage(const Store *store);
int median_tonnage(const Store *store);
void print_stats(const Store *store);
void print_state(const Store *store);

#endif

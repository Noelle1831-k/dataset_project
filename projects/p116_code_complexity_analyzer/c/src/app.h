#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ID_MAX 32
#define NAME_MAX 40
#define TOKEN_MAX 32
#define STORE_CAP 20000
#define HIST_MAX 512
#define FIELD_COUNT 5

#define PARSE_OK 0
#define PARSE_BAD 1
#define PARSE_RANGE 2

#define ACT_ADD 1
#define ACT_UPDATE 2
#define ACT_DEL 3

typedef struct Item Item;
typedef struct Store Store;
typedef struct History History;
typedef struct Action Action;

struct Item {
    char id[ID_MAX + 1];
    char name[NAME_MAX + 1];
    int loc;
    int branches;
    int loops;
    int depth;
    int dupes;
};

struct Action {
    int kind;
    char id[ID_MAX + 1];
    Item *snapshot;
    int field;
    int old_value;
};

struct History {
    Action entries[HIST_MAX];
    int size;
};

struct Store {
    Item *slots[STORE_CAP];
    int size;
};

/* parser.c */
int tokenize_line(char *line, char **tokens, int limit);
bool valid_id(const char *tok);
bool valid_name(const char *tok);
int parse_int(const char *tok, int lo, int hi, int *out);
bool need_args(int count, int expected);
const char *parse_error(int status);

/* store.c */
Item *item_new(const char *id, const char *name, int loc, int branches,
               int loops, int depth, int dupes);
Item *item_clone(const Item *src);
void item_free(Item *item);
int field_index(const char *name);
int item_get_field(const Item *item, int field);
void item_set_field(Item *item, int field, int value);
Store *store_new(void);
void store_free(Store *store);
int store_find(Store *store, const char *id);
bool store_has(Store *store, const char *id);
Item *store_get(Store *store, const char *id);
bool store_put(Store *store, Item *item);
bool store_remove(Store *store, const char *id);
int store_size(Store *store);
int store_sorted(Store *store, Item **out);

/* mutations.c */
int cyclomatic(const Item *item);
int penalty_of(const Item *item);
int score_of(const Item *item);
const char *grade_of(int score);
void hints_of(const Item *item, char *buf, size_t cap);
void cmd_add(Store *store, History *hist, char **tok, int count);
void cmd_update(Store *store, History *hist, char **tok, int count);
void cmd_del(Store *store, History *hist, char **tok, int count);
void cmd_compute(Store *store, char **tok, int count);

/* history.c */
void history_init(History *hist);
void history_push(History *hist, Action action);
int history_pop(History *hist, Action *out);
void history_clear(History *hist);
void cmd_undo(Store *store, History *hist);

/* query.c */
bool query_predicate(const Item *item, int min_score, int max_depth);
int query_select(Store *store, Item **out, int min_score, int max_depth);
void cmd_query(Store *store, char **tok, int count);

/* ranking.c */
bool rank_before(const Item *left, const Item *right);
void rank_sort(Item **items, int count);
int rank_top(Store *store, Item **out, int k);
void cmd_top(Store *store, char **tok, int count);

/* analytics.c */
int mean_of(const int *values, int count);
int median_of(int *values, int count);
void grade_counts(Item **items, int count, int *buckets);
void cmd_stats(Store *store, char **tok, int count);

/* main.c */
void dispatch(char **tok, int count, Store *store, History *hist);

#endif

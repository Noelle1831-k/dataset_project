#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 16
#define MAX_FILTERS 200
#define MAX_HISTORY 64
#define MAX_TAGS 6
#define MAX_TAG_LEN 16
#define MAX_NAME_LEN 32
#define MAX_CATEGORY_LEN 24

typedef struct {
    int id;
    char name[MAX_NAME_LEN + 1];
    char category[MAX_CATEGORY_LEN + 1];
    char tags[MAX_TAGS][MAX_TAG_LEN + 1];
    int tag_count;
    int strength;
    int favorite;
} Filter;

typedef struct {
    int count;
    Filter items[MAX_FILTERS];
} Store;

typedef struct {
    int count;
    Store snaps[MAX_HISTORY];
} History;

enum ResultCode {
    RES_OK = 0,
    RES_ARGS,
    RES_NUM,
    RES_RANGE,
    RES_NOT_FOUND,
    RES_DUP_ID,
    RES_FIELD,
    RES_TOKEN,
    RES_TAGS,
    RES_CAPACITY,
    RES_NO_UNDO
};

const char *result_error(int code);

int split_tokens(char *line, char **tokens, int max_tokens);
int parse_int_strict(const char *text, int *out);
int valid_token(const char *text, int limit);
int valid_tag(const char *text);
int parse_tags(const char *text, char tags[][MAX_TAG_LEN + 1], int *count);
void join_tags(const char tags[][MAX_TAG_LEN + 1], int count, char *out, int size);
int within_range(int value, int low, int high);

void store_init(Store *store);
int store_find(const Store *store, int fid);
Filter *store_find_ptr(Store *store, int fid);
int store_add(Store *store, const Filter *record);
int store_remove(Store *store, int fid);
void store_clone(Store *dest, const Store *src);
int store_count(const Store *store);

void history_init(History *history);
void history_push(History *history, const Store *store);
int history_count(const History *history);
int history_undo(History *history, Store *store);

int add_command(Store *store, History *history, int argc, char **args);
int update_command(Store *store, History *history, int argc, char **args);
int delete_command(Store *store, History *history, int argc, char **args);
int batch_command(Store *store, History *history, int argc, char **args,
                  int *affected);

void format_filter(const Filter *item, char *out, int size);
void query_list(Store *store, const char *category, const char *tag,
                int low, int high);
int query_get(Store *store, int fid);

int strength_component(const Filter *item);
int tag_component(const Filter *item);
int preference_component(const Filter *item);
int filter_score(const Filter *item);
void rank_print(Store *store, int limit, const char *category);

void stats_print(Store *store, const char *category);

#endif

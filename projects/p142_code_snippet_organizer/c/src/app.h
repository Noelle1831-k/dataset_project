#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TOKEN_MAX 160
#define MAX_TOKENS 16
#define TAG_MAX 16
#define MAX_TAGS 8
#define HISTORY_MAX 64

typedef struct {
    char sid[TAG_MAX];
    char lang[TAG_MAX];
    int size;
    int score;
    int uses;
    char tags[MAX_TAGS][TAG_MAX];
    int tag_count;
} Snippet;

typedef struct {
    Snippet *items;
    int count;
    int capacity;
} Store;

typedef struct {
    char action[8];
    Snippet *items;
    int count;
} Frame;

typedef struct {
    Frame frames[HISTORY_MAX];
    int depth;
} History;

int tokenize_line(const char *line, char tokens[][TOKEN_MAX], int limit);
int parse_uint_token(const char *token, int upper, int *out);
int valid_id(const char *value);
int valid_lang(const char *value);
int valid_tag(const char *value);
int parse_tags_token(const char *token, char tags[][TAG_MAX], int *count);
int parse_size_token(const char *token, int *out);
int parse_score_token(const char *token, int *out);
int parse_bound_token(const char *token, int *out);
int parse_k_token(const char *token, int *out);
void tag_csv(const char tags[][TAG_MAX], int count, char *out);

void store_init(Store *store);
void store_free(Store *store);
int store_insert(Store *store, const Snippet *item);
int store_remove(Store *store, const char *sid);
Snippet *store_find(Store *store, const char *sid);
Snippet *store_snapshot(const Store *store, int *count);
void store_restore(Store *store, Snippet *items, int count);
int store_unique_languages(const Store *store);
int store_unique_tags(const Store *store);

void history_record(History *history, Store *store, const char *action);
int history_undo(History *history, Store *store, char *action);
void history_free(History *history);

void add_item(Store *store, History *history, const char *sid,
    const char *lang, int size, int score, const char tags[][TAG_MAX],
    int tag_count);
void modify_item(Store *store, History *history, const char *sid,
    int size, int score, const char tags[][TAG_MAX], int tag_count);
void use_item(Store *store, History *history, const char *sid);
void drop_item(Store *store, History *history, const char *sid);

int snippet_matches(const Snippet *item, const char *lang, const char *tag,
    int low, int high);
void print_search(Store *store, const char *lang, const char *tag,
    int low, int high);

int snippet_relevance(const Snippet *item);
void print_rank(Store *store, const char *tag, int limit);

void print_stats(Store *store);

int handle_find(Store *store, char tokens[][TOKEN_MAX], int count);
int dispatch(Store *store, History *history, char tokens[][TOKEN_MAX],
    int count);
int run(void);

#endif

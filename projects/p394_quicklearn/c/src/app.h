#ifndef QUICKLEARN_APP_H
#define QUICKLEARN_APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CARDS 3000
#define HISTORY_LIMIT 32
#define ID_MAX 24
#define TITLE_MAX 120
#define K_LIMIT 3000
#define TOKEN_MAX 128
#define LINE_MAX 1024

typedef struct {
    char cid[ID_MAX + 1];
    char category[ID_MAX + 1];
    int difficulty;
    int minutes;
    int score;
    char title[TITLE_MAX + 1];
} Card;

typedef struct {
    Card *cards;
    int count;
} Store;

typedef struct {
    Store frames[HISTORY_LIMIT];
    int count;
} History;

/* parser.c */
int tokenize_line(char *line, char *tokens[], int max_tokens);
bool parse_int(const char *tok, int *out);
bool parse_range(const char *tok, int lo, int hi, int *out);
bool parse_id(const char *tok, char *out);
bool parse_category(const char *tok, char *out);
bool join_title(char *tokens[], int count, int start, char *out);
void copy_str(char *dst, size_t size, const char *src);

/* store.c */
void store_init(Store *store);
void store_free(Store *store);
int store_count(const Store *store);
int store_index_of(const Store *store, const char *cid);
Card *store_find(Store *store, const char *cid);
bool store_insert(Store *store, const Card *card);
bool store_remove(Store *store, const char *cid);
int card_density(const Card *card);

/* mutations.c */
void cmd_add(Store *store, History *hist, char *tokens[], int count);
void cmd_update(Store *store, History *hist, char *tokens[], int count);
void cmd_delete(Store *store, History *hist, char *tokens[], int count);
bool validate_title(const char *title);

/* history.c */
void history_init(History *hist);
void history_free(History *hist);
void history_push(History *hist, const Store *store);
bool history_pop(History *hist, Store *store);
void cmd_undo(Store *store, History *hist, char *tokens[], int count);

/* query.c */
bool card_matches_category(const Card *card, const char *category);
int query_select(const Store *store, const char *category, int min_score,
                 Card *out, int max_out);

/* ranking.c */
int rank_compare(const void *a, const void *b);
int density_compare(const void *a, const void *b);
void cmd_top(Store *store, char *tokens[], int count);
void cmd_plan(Store *store, char *tokens[], int count);

/* analytics.c */
void cmd_stats(Store *store, char *tokens[], int count);

/* main.c */
void dispatch(Store *store, History *hist, char *tokens[], int count);

#endif

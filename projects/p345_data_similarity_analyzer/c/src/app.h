#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_DATASETS 16
#define MAX_TOKENS 64
#define MAX_ADD 20
#define MAX_HISTORY 64
#define MAX_K 64
#define ID_LEN 12
#define TOKEN_LEN 16
#define WORD_LEN 31
#define MAX_WORDS 32
#define MAX_GLOBAL (MAX_DATASETS * MAX_TOKENS)

typedef struct {
    char ds_id[ID_LEN + 1];
    char tokens[MAX_TOKENS][TOKEN_LEN + 1];
    int total;
} Dataset;

typedef struct {
    Dataset datasets[MAX_DATASETS];
    int count;
} Store;

typedef struct {
    char kind[8];
    char ds_id[ID_LEN + 1];
    int existed;
    int total;
    char tokens[MAX_TOKENS][TOKEN_LEN + 1];
} UndoRecord;

typedef struct {
    UndoRecord records[MAX_HISTORY];
    int count;
} History;

int is_alnum(char ch);
int is_valid_id(const char *text);
int is_valid_token(const char *text);
int parse_uint(const char *text, long long *out);
const char *parse_metric(const char *text);
int valid_tokens(char (*tokens)[WORD_LEN + 1], int count);
int split_line(const char *line, char (*words)[WORD_LEN + 1], int max_words);

void store_init(Store *store);
Dataset *store_get(Store *store, const char *ds_id);
int store_count(const Store *store);
int store_can_create(const Store *store);
Dataset *store_create(Store *store, const char *ds_id);
void store_remove(Store *store, const char *ds_id);
int store_collect_sorted(Store *store, Dataset **out);

void cmd_add(Store *store, History *history, char (*args)[WORD_LEN + 1], int argc);
void cmd_del(Store *store, History *history, char (*args)[WORD_LEN + 1], int argc);
void cmd_merge(Store *store, History *history, char (*args)[WORD_LEN + 1], int argc);
int replace_from_history(Store *store, const char *ds_id, int existed,
                         char (*tokens)[TOKEN_LEN + 1], int total);

void history_init(History *history);
void history_record(History *history, const char *kind, const char *ds_id,
                    int existed, const Dataset *dataset);
int history_size(const History *history);
void cmd_undo(Store *store, History *history);

int collect_counts(const Dataset *dataset, char (*names)[TOKEN_LEN + 1], int *counts);
void summarize(const Dataset *dataset, int *total, int *unique_count, char *top);
void cmd_get(Store *store, char (*args)[WORD_LEN + 1], int argc);
void cmd_list(Store *store, char (*args)[WORD_LEN + 1], int argc);

long long integer_sqrt(long long value);
int sim_score(const Dataset *left, const Dataset *right, const char *metric);
void cmd_sim(Store *store, char (*args)[WORD_LEN + 1], int argc);
void cmd_stats(Store *store);

void cmd_near(Store *store, char (*args)[WORD_LEN + 1], int argc);

#endif

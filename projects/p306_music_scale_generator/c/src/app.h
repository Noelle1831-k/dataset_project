#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ID_MIN_LEN 1
#define ID_MAX_LEN 12
#define INT_MAX_DIGITS 9
#define PATTERN_MAX_DEGREES 12
#define OFFSET_MIN 0
#define OFFSET_MAX 11
#define ROOT_MIN 0
#define ROOT_MAX 11
#define MAX_HISTORY 64
#define MAX_K 64
#define MIN_OCTAVES 1
#define MAX_OCTAVES 6
#define STORE_CAPACITY 1024
#define MAX_TOKENS 8
#define TOKEN_LEN 96

typedef struct {
    char scale_id[16];
    int root;
    int pattern[PATTERN_MAX_DEGREES];
    int degrees;
} Scale;

typedef struct {
    Scale items[STORE_CAPACITY];
    int count;
    int sequence;
} Store;

typedef struct {
    int kind;
    char scale_id[16];
    int root;
    int pattern[PATTERN_MAX_DEGREES];
    int degrees;
} HistoryEntry;

typedef struct {
    HistoryEntry entries[MAX_HISTORY];
    int count;
} History;

enum { HIST_CREATE = 0, HIST_UPDATE = 1, HIST_DELETE = 2 };

void store_init(Store *store);
int store_find(const Store *store, const char *scale_id);
bool store_put(Store *store, const Scale *scale);
bool store_remove(Store *store, const char *scale_id);
int store_sorted_indices(const Store *store, int *out);
int scale_span(const Scale *scale);

int split_tokens(const char *line, char tokens[][TOKEN_LEN]);
bool parse_int(const char *token, long long *out);
bool valid_id(const char *token);
bool parse_pattern(const char *token, int *out, int *degrees);
void note_name(int midi, char *out, size_t out_size);

void history_init(History *history);
void history_record_create(History *history, const char *scale_id);
void history_record_update(History *history, const char *scale_id, const Scale *before);
void history_record_delete(History *history, const char *scale_id, const Scale *before);
int history_undo(History *history, int steps, Store *store);

void cmd_define(Store *store, History *history, char tokens[][TOKEN_LEN], int count);
void cmd_update(Store *store, History *history, char tokens[][TOKEN_LEN], int count);
void cmd_delete(Store *store, History *history, char tokens[][TOKEN_LEN], int count);
void cmd_undo(Store *store, History *history, char tokens[][TOKEN_LEN], int count);
void cmd_notes(Store *store, char tokens[][TOKEN_LEN], int count);
void cmd_rank(Store *store, char tokens[][TOKEN_LEN], int count);
void cmd_stats(Store *store, char tokens[][TOKEN_LEN], int count);

void expand_notes(const Scale *scale, int octaves, int *out, int *out_count);
void rank_report(Store *store, int limit, int root_filter);

#endif

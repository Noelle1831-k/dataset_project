#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TOKEN_MAX 96
#define MAX_TOKENS 10
#define MAX_FILES 4096
#define MAX_HISTORY 4096

typedef struct {
    char file_id[65];
    char module[65];
    long long total;
    long long covered;
} Record;

typedef struct {
    Record items[MAX_FILES];
    int count;
} Store;

typedef struct {
    char kind[8];
    char file_id[65];
    int has_prev;
    Record prev;
} HistoryEntry;

typedef struct {
    HistoryEntry items[MAX_HISTORY];
    int count;
} Journal;

int split_tokens(const char *line, char tokens[MAX_TOKENS][TOKEN_MAX]);
int is_int_token(const char *text);
long long to_int(const char *text);
int valid_name(const char *text);
int expect_args(int argc, int low, int high);
long long parse_positive(const char *text);
long long parse_bounded(const char *text, long long low, long long high);
int parse_module(char tokens[MAX_TOKENS][TOKEN_MAX], int argc, int index, char *out);

Record *store_find(Store *store, const char *file_id);
int store_insert(Store *store, const Record *rec);
int store_remove(Store *store, const char *file_id, Record *out);
int collect_records(Store *store, const char *module, Record **out, int capacity);
int compare_id(const void *left, const void *right);
int compare_bp_id(const void *left, const void *right);

long long coverage_bp(long long total, long long covered);
long long record_bp(const Record *rec);
const char *band_for(long long bp);

void handle_add(Store *store, Journal *journal, char tokens[MAX_TOKENS][TOKEN_MAX], int argc);
void handle_upd(Store *store, Journal *journal, char tokens[MAX_TOKENS][TOKEN_MAX], int argc);
void handle_del(Store *store, Journal *journal, char tokens[MAX_TOKENS][TOKEN_MAX], int argc);

void push_entry(Journal *journal, const char *kind, const char *file_id, const Record *prev);
int undo_last(Store *store, Journal *journal, long long n);

void handle_list(Store *store, char tokens[MAX_TOKENS][TOKEN_MAX], int argc);
void handle_rank(Store *store, char tokens[MAX_TOKENS][TOKEN_MAX], int argc);
void handle_stats(Store *store, char tokens[MAX_TOKENS][TOKEN_MAX], int argc);
void handle_heat(Store *store, char tokens[MAX_TOKENS][TOKEN_MAX], int argc);

#endif

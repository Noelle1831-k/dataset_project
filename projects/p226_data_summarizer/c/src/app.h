#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_IDENT 24
#define MAX_DATASETS 32
#define MAX_ROWS 2000
#define MAX_HISTORY 4096
#define MAX_TOKENS 8
#define TOKEN_LEN 64

typedef struct {
    char words[MAX_TOKENS][TOKEN_LEN];
    int count;
} Tokens;

typedef struct {
    int rid;
    char name[MAX_IDENT + 1];
    char group[MAX_IDENT + 1];
    int value;
} Record;

typedef struct {
    char name[MAX_IDENT + 1];
    Record rows[MAX_ROWS];
    int size;
    int next_id;
} Dataset;

typedef struct {
    Dataset items[MAX_DATASETS];
    int count;
} Store;

typedef struct {
    char kind[16];
    char ds[MAX_IDENT + 1];
    int rid;
    char field[16];
    char old_str[MAX_IDENT + 1];
    int old_int;
    int pos;
    int prev_next_id;
    Record record;
} Entry;

typedef struct {
    Entry items[MAX_HISTORY];
    int size;
} History;

typedef struct {
    bool present;
    char field[16];
    int rid;
} UndoResult;

typedef struct {
    long long count;
    long long sum;
    long long minimum;
    long long maximum;
    long long mean;
    long long median;
    long long mode;
    long long range;
} Summary;

typedef struct {
    char name[MAX_IDENT + 1];
    int hits;
} GroupCount;

bool is_alpha_char(char ch);
bool is_digit_char(char ch);
bool is_ident(const char *token);
bool parse_integer(const char *token, int *out);
bool parse_uint(const char *token, int *out);
void tokenize_line(const char *line, Tokens *tokens);
void command_of(const Tokens *tokens, char *out, size_t cap);
void copy_str(char *dst, const char *src, size_t cap);

Dataset *store_find(Store *store, const char *name);
Dataset *store_create(Store *store, const char *name);
int store_row_index(const Dataset *dataset, int rid);
bool store_remove_at(Dataset *dataset, int index, Record *out);
void store_insert_at(Dataset *dataset, const Record *record, int index);
int store_allocate(Dataset *dataset);

bool history_push(History *history, const Entry *entry);
bool history_pop(History *history, Entry *out);
UndoResult undo_once(Store *store, History *history);
void do_undo(Store *store, Tokens *tokens, History *history);

void do_create(Store *store, Tokens *tokens);
void do_add(Store *store, Tokens *tokens, History *history);
void do_update(Store *store, Tokens *tokens, History *history);
void do_delete(Store *store, Tokens *tokens, History *history);

int collect_rows(const Dataset *dataset, const char *group, Record *out, int cap,
                 bool filtered);
int count_matches(const Dataset *dataset, const char *group, bool filtered);
void print_row(const Record *record);
void do_list(Store *store, Tokens *tokens);

void do_rank(Store *store, Tokens *tokens);

long long trunc_div(long long numer, long long denom);
void format_scaled(long long units, char *out, size_t cap);
void compute_summary(const int *values, int count, Summary *out);
void do_summary(Store *store, Tokens *tokens);
void do_groups(Store *store, Tokens *tokens);

#endif

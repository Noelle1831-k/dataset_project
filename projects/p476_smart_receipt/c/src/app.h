#ifndef APP_H
#define APP_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define CAPACITY 2048
#define MAX_ID_LEN 12
#define MAX_NAME_LEN 24
#define MAX_CAT_LEN 16
#define HISTORY_LIMIT 4096
#define RANK_LIMIT 100
#define MAX_AMOUNT 100000000LL
#define MAX_TOKENS 24
#define MAX_LINE 4096

enum { OP_ADD = 0, OP_UPD = 1, OP_DEL = 2 };
enum { FIELD_NONE = 0, FIELD_AMOUNT = 1, FIELD_DATE = 2,
       FIELD_MERCHANT = 3, FIELD_CATEGORY = 4 };

typedef struct {
    char rid[MAX_ID_LEN + 1];
    long long date;
    char merchant[MAX_NAME_LEN + 1];
    long long amount;
    char category[MAX_CAT_LEN + 1];
} Receipt;

typedef struct {
    Receipt items[CAPACITY];
    int count;
} Store;

typedef struct {
    int op;
    char rid[MAX_ID_LEN + 1];
    int field;
    long long old_num;
    char old_text[MAX_NAME_LEN + 1];
    Receipt snap;
} Frame;

typedef struct {
    Frame *frames;
    int count;
    int capacity;
} History;

int tokenize(char *line, char **tokens, int max_tokens);
bool parse_id(const char *tok, char *out);
bool parse_name(const char *tok, int limit, char *out);
bool parse_category(const char *tok, bool allow_star, char *out);
bool parse_int(const char *tok, long long low, long long high, long long *out);
bool parse_date(const char *tok, long long *out);
bool parse_amount(const char *tok, bool allow_zero, long long *out);
int days_in_month(int year, int month);
void format_date(long long value, char *out);

void store_init(Store *store);
int store_find(const Store *store, const char *rid);
Receipt *store_get(Store *store, const char *rid);
bool store_insert(Store *store, const Receipt *receipt);
bool store_remove(Store *store, const char *rid);
bool store_full(const Store *store);

void history_init(History *history);
void history_free(History *history);
void history_record_add(History *history, const Receipt *receipt);
void history_record_upd(History *history, const Receipt *receipt, int field);
void history_record_del(History *history, const Receipt *receipt);
void history_undo(History *history, Store *store);

void apply_add(Store *store, History *history, char **args, int argc);
void apply_upd(Store *store, History *history, char **args, int argc);
void apply_del(Store *store, History *history, char **args, int argc);

void project(const Receipt *receipt, char *out);
bool in_window(const Receipt *receipt, const char *category,
               long long date_lo, long long date_hi,
               long long amount_lo, long long amount_hi);
int scan(const Store *store, const char *category, long long date_lo,
         long long date_hi, long long amount_lo, long long amount_hi,
         Receipt *out);
int compare_ranked(const void *left, const void *right);
void handle_get(Store *store, char **args, int argc);
void handle_list(Store *store, char **args, int argc);

int select_top(const Store *store, long long k, const char *category,
               long long date_lo, long long date_hi, Receipt *out);
void handle_top(Store *store, char **args, int argc);

long long median_of(const long long *values, int n);
void summarize(const Receipt *items, int n, long long *stats);
void handle_stat(Store *store, char **args, int argc);
#endif

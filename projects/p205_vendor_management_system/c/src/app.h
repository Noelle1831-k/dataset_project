#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME 32
#define MAX_SCORE 1000
#define MAX_SPEND 100000000LL
#define MAX_DELTA 500
#define MAX_ID 1000000000
#define MAX_TOKEN_LEN 64
#define MAX_TOKENS 12
#define MAX_HISTORY 64

typedef enum {
    ERR_NONE = 0,
    ERR_SYNTAX_CODE,
    ERR_ARG_CODE,
    ERR_RANGE_CODE
} ErrorCode;

typedef struct {
    int id;
    char name[MAX_NAME + 1];
    char tier;
    int score;
    long long spend;
} Vendor;

typedef struct {
    Vendor *items;
    int count;
    int cap;
} Store;

typedef struct {
    Vendor *items;
    int count;
} Frame;

typedef struct {
    Frame frames[MAX_HISTORY];
    int depth;
} History;

typedef struct {
    int id;
    char field[MAX_TOKEN_LEN];
    char text[MAX_TOKEN_LEN];
    long long number;
    bool numeric;
} UpdateArgs;

typedef struct {
    int limit;
    char tier;
    bool filtered;
} TopArgs;

typedef char TokenList[MAX_TOKENS][MAX_TOKEN_LEN];

const char *error_text(ErrorCode code);
int tokenize(char *line, TokenList tokens);
bool parse_ll(const char *text, long long *value);
bool parse_uint_text(const char *text, long long *value);
bool valid_name(const char *text);
bool valid_tier(const char *text);
bool valid_field(const char *text);
bool in_range(long long value, long long low, long long high);
ErrorCode parse_add(TokenList tokens, int count, Vendor *out);
ErrorCode parse_update(TokenList tokens, int count, UpdateArgs *out);
ErrorCode parse_review(TokenList tokens, int count, int *id, int *delta);
ErrorCode parse_id(const char *text, int *id);
ErrorCode parse_top(TokenList tokens, int count, TopArgs *out);
ErrorCode parse_list(TokenList tokens, int count, char *tier);
ErrorCode parse_alerts(TokenList tokens, int count);

void store_init(Store *store);
void store_free(Store *store);
int store_index(const Store *store, int id);
bool store_has(const Store *store, int id);
Vendor *store_get(Store *store, int id);
bool store_reserve(Store *store, int need);
bool store_put(Store *store, const Vendor *vendor);
bool store_remove(Store *store, int id);
int store_count(const Store *store);
int store_tier_count(const Store *store, char tier);

bool add_vendor(Store *store, const Vendor *vendor);
bool update_vendor(Store *store, const UpdateArgs *args);
bool delete_vendor(Store *store, int id);
int review_vendor(Store *store, int id, int delta);
bool is_alert(const Vendor *vendor);

Vendor *find_vendor(Store *store, int id);
int list_by_tier(Store *store, char tier, Vendor **out, int cap);
int alert_vendors(Store *store, Vendor **out, int cap);
int alert_count(Store *store);

bool compare_rows(const Vendor *left, const Vendor *right);
void sort_rows(Vendor **rows, int count);
int top_vendors(Store *store, const TopArgs *args, Vendor **out, int cap);

void format_row(const Vendor *vendor, char *buffer, size_t size);
long long total_spend(const Store *store);
long long total_score(const Store *store);
int median_score(const Store *store);
void tier_totals(const Store *store, int totals[3]);

void history_init(History *history);
void history_free(History *history);
void history_record(History *history, const Store *store);
bool history_undo(History *history, Store *store);
int history_depth(const History *history);

#endif

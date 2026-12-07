#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CAPACITY 64
#define MAX_HISTORY 32
#define NAME_LEN 25
#define MAX_TOKENS 16
#define OUT_CAP 4096

typedef struct {
    int rid;
    char name[NAME_LEN];
    int sev;
    int cat;
    int hits;
    int en;
} Rule;

typedef struct {
    Rule rules[CAPACITY];
    int count;
} RuleSet;

typedef struct {
    RuleSet current;
    RuleSet history[MAX_HISTORY];
    int hist_len;
    int seq;
} Store;

void trim_copy(const char *src, char *dst, int cap);
int split_tokens(const char *line, char *work, int work_cap, char *tokens[], int max_tokens);
bool equals_ci(const char *left, const char *right);
bool parse_int(const char *text, long long *out);
bool parse_uint(const char *text, int *out);
bool parse_positive(const char *text, int *out);
bool parse_name(const char *text, char *out);
bool in_range(const char *text, int low, int high, int *out);
bool parse_payload(const char *text, int *cats, int *hits, int *count);

void store_init(Store *store);
int store_size(const Store *store);
int store_find(const Store *store, int rid);
bool store_insert(Store *store, const Rule *rule);
bool store_remove(Store *store, int rid);
void store_snapshot(Store *store);
int store_restore(Store *store);

void cmd_add(Store *store, char *tokens[], int ntokens, char *out, int cap);
void cmd_upd(Store *store, char *tokens[], int ntokens, char *out, int cap);
void cmd_del(Store *store, char *tokens[], int ntokens, char *out, int cap);
void cmd_tog(Store *store, char *tokens[], int ntokens, char *out, int cap);

void cmd_undo(Store *store, char *out, int cap);
int history_depth(const Store *store);
void history_trim(Store *store);
int history_peek_size(const Store *store);

void cmd_list(Store *store, char *out, int cap);
void cmd_scan(Store *store, const char *payload, char *out, int cap);
int rule_risk(const Rule *rule);
int rule_weight(const Rule *rule);
void cmd_top(Store *store, int k, char *out, int cap);
void cmd_stats(Store *store, char *out, int cap);

void dispatch(Store *store, const char *keep, char *tokens[], int ntokens, char *out, int cap);

#endif

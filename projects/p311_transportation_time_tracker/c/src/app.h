#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 200
#define MAX_ID 17
#define MAX_MODE 8
#define HISTORY_LIMIT 256
#define OUT_MAX 24576
#define TOKEN_MAX 10

#define ERR_NONE 0
#define ERR_ARGS 1
#define ERR_RANGE 2
#define ERR_MODE 3

typedef struct {
    char id[MAX_ID];
    char mode[MAX_MODE];
    int dist;
    int start;
    int traffic;
    int dur;
    int actual;
} Record;

typedef struct {
    Record items[MAX_RECORDS];
    int count;
} Store;

typedef struct {
    char kind[8];
    char id[MAX_ID];
    Record rec;
    int prev;
} HistoryEntry;

typedef struct {
    HistoryEntry entries[HISTORY_LIMIT];
    int count;
} History;

const char *err_name(int code);

int split_tokens(char *line, char *tokens[], int max_tokens);
int parse_id(const char *tok, char *out);
int parse_int(const char *tok, int lo, int hi, int *out);
int parse_mode(const char *tok, char *out);
int mode_or_all(const char *tok, char *out);
void cmd_word(const char *tok, char *out);

void store_init(Store *st);
int store_count(const Store *st);
Record *store_get(Store *st, const char *rid);
bool store_has(const Store *st, const char *rid);
bool store_insert(Store *st, const Record *rec);
bool store_replace(Store *st, const Record *rec);
bool store_remove(Store *st, const char *rid);
int store_all(const Store *st, Record *out);

void history_init(History *h);
int history_depth(const History *h);
void history_record_add(History *h, const char *rid);
void history_record_delete(History *h, const Record *rec);
void history_record_update(History *h, const Record *rec);
void history_record_done(History *h, const char *rid, int prev);
bool history_undo(History *h, Store *st, int *left);

int analytics_estimate(const char *mode, int dist, int start, int traffic);
bool analytics_has_delay(const Record *rec);
int analytics_delay(const Record *rec);
void analytics_format_stats(const Record *records, int n, char *out, int cap);

bool query_matches(const Record *rec, const char *mode);
int query_select(const Record *records, int n, const char *mode, Record *out);
int query_count_mode(const Record *records, int n, const char *mode);

int ranking_rank(const Record *records, int n, int k, Record *out);
void ranking_format(const Record *ordered, int n, char *out, int cap);

void mutations_add(Store *st, History *hist, char *tokens[], int n, char *out, int cap);
void mutations_upd(Store *st, History *hist, char *tokens[], int n, char *out, int cap);
void mutations_del(Store *st, History *hist, char *tokens[], int n, char *out, int cap);
void mutations_done(Store *st, History *hist, char *tokens[], int n, char *out, int cap);

#endif

#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ID 1000000
#define MAX_RISK 10000
#define ALERT_RISK 9000
#define STORE_CAPACITY 4000
#define HISTORY_LIMIT 512
#define ASSET_MAX 32
#define STATE_MAX 8
#define TOKEN_MAX 16
#define OUT_MAX 96

typedef struct {
    int iid;
    int sev;
    int risk;
    char asset[ASSET_MAX + 1];
    char state[STATE_MAX];
} Item;

typedef struct {
    Item items[STORE_CAPACITY];
    int count;
} Store;

typedef struct {
    bool existed;
    int iid;
    int sev;
    int risk;
    char asset[ASSET_MAX + 1];
    char state[STATE_MAX];
} Snapshot;

typedef struct {
    Snapshot entries[HISTORY_LIMIT];
    int count;
} History;

typedef struct {
    bool ok;
    int value;
    const char *err;
    char text[ASSET_MAX + 1];
} ParseResult;

void store_init(Store *store);
int store_find(const Store *store, int iid);
int store_insert(Store *store, const Item *item);
bool store_remove_at(Store *store, int idx, Item *out);
int store_count(const Store *store);

void history_init(History *history);
void history_record(History *history, bool existed, const Item *item, int iid);
void history_undo(History *history, Store *store, char *out, size_t out_len);

int split_line(char *line, char *tokens[], int max_tokens);
bool parse_signed_int(const char *text, long long *out);
ParseResult parse_id(const char *text);
ParseResult parse_sev(const char *text);
ParseResult parse_risk(const char *text);
ParseResult parse_state(const char *text);
ParseResult parse_asset(const char *text);
ParseResult parse_filter_state(const char *text);

void do_add(Store *store, History *history, int iid, int sev, int risk,
            const char *asset, const char *state, char *out, size_t out_len);
void do_update(Store *store, History *history, int iid, int sev, int risk,
               const char *state, char *out, size_t out_len);
void do_delete(Store *store, History *history, int iid, char *out, size_t out_len);

void cmd_query(const Store *store, const char *state, int min_risk);
void cmd_scan(const Store *store, const char *prefix, int min_risk);
void cmd_alerts(const Store *store);

void cmd_top(const Store *store, int k);
void cmd_stats(const Store *store);

#endif

#ifndef P208_APP_H
#define P208_APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 4096
#define MAX_QTY 9999
#define MAX_VALUE 999999
#define MAX_EXPIRES 99999
#define MAX_HISTORY 200
#define MAX_LIMIT 1000
#define TOK_LEN 32
#define MAX_TOK 10
#define LINE_LEN 128
#define OUT_CAP (2 * MAX_ITEMS + 8)

#define ERR_NONE 0
#define ERR_ARG 1
#define ERR_DUP_ID 2
#define ERR_NO_ID 3
#define ERR_EMPTY_HISTORY 4
#define ERR_CMD 5

typedef struct {
    int id;
    char name[25];
    char cat[25];
    int qty;
    int value;
    int expires;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int count;
    int revision;
} Store;

typedef struct {
    char kind[8];
    int id;
    Item item;
    int touched_ids[MAX_ITEMS];
    int touched_expires[MAX_ITEMS];
    int touched_count;
} HistoryEntry;

typedef struct {
    HistoryEntry entries[MAX_HISTORY];
    int depth;
    int head;
    int dropped;
} History;

typedef struct {
    char lines[OUT_CAP][LINE_LEN];
    int count;
    int overflow;
} OutBuf;

typedef struct {
    char cat[25];
    char sort_key[12];
    int limit;
    char substr[25];
} ListPlan;

/* output buffer helpers (store.c) */
void out_reset(OutBuf *buf);
void out_add(OutBuf *buf, const char *text);
void out_add1(OutBuf *buf, const char *fmt, long long a);
void out_addf(OutBuf *buf, const char *fmt, long long a, long long b);
void out_flush(const OutBuf *buf);

/* parser.c */
int p_is_digit(char ch);
int p_parse_int(const char *text, long long *out);
int p_is_token(const char *text);
int p_in_range(long long value, long long low, long long high);
int p_tokenize(const char *line, char (*tok)[TOK_LEN], int max_tok);
int p_parse_fields(char (*tok)[TOK_LEN], int start, int count, long long *out);
void p_upper(char *text);
void p_lower(char *text);

/* store.c */
long long item_total(const Item *item);
const char *item_status(const Item *item);
void store_init(Store *store);
int store_find(const Store *store, int item_id);
int store_has(const Store *store, int item_id);
Item *store_get(Store *store, int item_id);
int store_put(Store *store, const Item *item);
int store_drop(Store *store, int item_id);
int store_at_capacity(const Store *store);
long long store_total_value(const Store *store);
long long store_total_qty(const Store *store);
int store_count_expired(const Store *store);

/* mutations.c */
const char *err_name(int code);
int build_item(long long item_id, const char *name, const char *cat, long long qty,
               long long value, long long expires, Item *out);
int add_item(Store *store, char (*tok)[TOK_LEN], int nt, HistoryEntry *entry, OutBuf *out);
int update_item(Store *store, char (*tok)[TOK_LEN], int nt, HistoryEntry *entry, OutBuf *out);
int remove_item(Store *store, char (*tok)[TOK_LEN], int nt, HistoryEntry *entry, OutBuf *out);
int tick_items(Store *store, char (*tok)[TOK_LEN], int nt, HistoryEntry *entry, OutBuf *out);

/* history.c */
void history_init(History *journal);
int history_push(History *journal, const HistoryEntry *entry);
int history_pop(History *journal, HistoryEntry *out);
int history_restore(const HistoryEntry *entry, Store *store);
int history_undo(History *journal, Store *store, char *kind, int kind_len, int *err);

/* ranking.c */
int rank_compare(const Item *a, const Item *b, const char *key);
void rank_sort(Item *items, int count, const char *key);
int rank_best(const Item *items, int count);

/* query.c */
int query_parse_list(char (*tok)[TOK_LEN], int nt, ListPlan *plan);
int query_run_list(Store *store, char (*tok)[TOK_LEN], int nt, OutBuf *out);

 /* analytics.c */
long long ana_mean(long long value_sum, int count);
long long ana_median(const long long *values, int count);
void ana_stats(Store *store, OutBuf *out);

/* main.c */
int dispatch_command(Store *store, History *journal, const char *cmd,
                     char (*tok)[TOK_LEN], int nt, OutBuf *out);

#endif

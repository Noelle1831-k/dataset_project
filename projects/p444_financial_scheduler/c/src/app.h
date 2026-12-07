#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STORE_CAPACITY 2000
#define ARG_LIMIT 8
#define OP_ADD 0
#define OP_UPDATE 1
#define OP_DELETE 2
#define RC_OK 0
#define RC_DUP 1
#define RC_NOTFOUND 2
#define RC_CAPACITY 3

typedef struct Entry {
    char *id;
    char *kind;
    int amount;
    int day;
    char *category;
} Entry;

typedef struct Store {
    Entry *rows;
    int count;
    int capacity;
} Store;

typedef struct Record {
    int op;
    char *id;
    Entry prev;
    int has_prev;
} Record;

typedef struct History {
    Record *items;
    int count;
    int capacity;
} History;

int split_line(char *line, char *command, char **args, int max_args);
bool parse_uint(const char *text, int low, int high, int *out);
bool parse_day(const char *text, int *out);
bool parse_amount(const char *text, int *out);
bool parse_kind(const char *text, char *out, size_t cap);
bool valid_token(const char *text);
bool valid_id(const char *text);
bool valid_category(const char *text);

void entry_init(Entry *entry, const char *id, const char *kind, int amount, int day, const char *category);
void entry_clone(Entry *dst, const Entry *src);
void entry_free(Entry *entry);
void store_init(Store *store);
void store_free(Store *store);
int store_find(const Store *store, const char *id);
void store_append_move(Store *store, Entry *entry);
void store_put_clone(Store *store, const Entry *entry);
void store_remove(Store *store, int index, Entry *out);

int add_entry(Store *store, const char *id, const char *kind, int amount, int day, const char *category, Record *record);
int update_entry(Store *store, const char *id, int amount, int day, const char *category, Record *record);
int delete_entry(Store *store, const char *id, Record *record);

void history_init(History *history);
void history_free(History *history);
void history_push(History *history, const Record *record);
int history_pop(History *history, Record *record);
void apply_inverse(Store *store, const Record *record);
const char *op_name(int op);
void record_free(Record *record);

bool in_window(const Entry *entry, int low, int high);
bool matches_kind(const Entry *entry, const char *kind);
Entry **scan(const Store *store, int low, int high, const char *kind, int *count);
Entry **list_schedule(const Store *store, int low, int high, const char *kind, int *count);

bool rank_less(const Entry *left, const Entry *right);
Entry **ordered_entries(const Store *store, int low, int high, const char *kind, int *count);
Entry **rank_schedule(const Store *store, int low, int high, int limit, const char *kind, int *shown_count, int *total);

void summary_line(const Store *store, int low, int high, char *out, size_t cap);

#endif

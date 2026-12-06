#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_AMOUNT 1000000000
#define MAX_HISTORY 100
#define MAX_TOKENS 64
#define WORD_CAP 48

typedef struct {
    int eid;
    char kind[4];
    char category[WORD_CAP];
    int amount;
    int has_note;
    char note[WORD_CAP];
} Entry;

typedef struct {
    Entry *items;
    int count;
    int capacity;
} EntryVec;

typedef struct {
    EntryVec rows;
    int limit;
    int next_id;
} Store;

typedef struct {
    EntryVec rows;
    int limit;
    int next_id;
} Snapshot;

typedef struct {
    Snapshot *frames;
    int count;
    int capacity;
} History;

int parse_int_token(const char *token, int *value);
int parse_positive_token(const char *token, int *value, const char **code);
int parse_word_token(const char *token);
int split_line(char *raw, char **tokens, int max_tokens);

void store_init(Store *st);
void store_free(Store *st);
Entry *store_find(Store *st, int eid);
int store_find_index(Store *st, int eid);
Entry *store_insert(Store *st, const char *kind, const char *category, int amount, int has_note, const char *note);
int store_remove_at(Store *st, int index);
void store_snapshot(const Store *st, Snapshot *snap);
void snapshot_free(Snapshot *snap);
void store_restore(Store *st, const Snapshot *snap);

void history_init(History *hist);
void history_push(History *hist, const Snapshot *snap);
int history_pop(History *hist, Snapshot *out);
void history_free(History *hist);

void mutate_add(Store *st, History *hist, const char *kind, const char *category, int amount, int has_note, const char *note);
void mutate_update(Store *st, History *hist, int eid, int amount);
void mutate_delete(Store *st, History *hist, int eid);
void mutate_limit(Store *st, History *hist, int limit);
void mutate_undo(Store *st, History *hist);

void query_list(Store *st, const char *category);
void query_totals(const Store *st, const char *category, int *count, int *total);

void ranking_top(Store *st, int k);
void ranking_best_category(const Store *st, char *name, int name_cap, int *total);

void analytics_stats(const Store *st);
void analytics_balance(const Store *st);

#endif

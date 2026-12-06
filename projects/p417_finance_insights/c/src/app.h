#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 4096
#define MAX_HISTORY 4096
#define MAX_CATEGORY 16
#define MAX_TOKENS 12
#define LINE_SIZE 1024

typedef struct {
    int id;
    char type;
    long long amount;
    char category[MAX_CATEGORY + 1];
    int date;
} Tx;

typedef struct {
    Tx items[MAX_ITEMS];
    int count;
} LedgerStore;

typedef struct {
    char kind[8];
    int id;
    int has_before;
    Tx before;
} ActionEntry;

typedef struct {
    ActionEntry actions[MAX_HISTORY];
    int depth;
} ActionHistory;

int all_digits(const char *text);
int is_leap(int year);
int days_in_month(int year, int month);
const char *parse_id(const char *text, int *out);
const char *parse_type(const char *text, char *out);
const char *parse_amount(const char *text, long long *out);
const char *parse_category(const char *text, char *out);
const char *parse_date(const char *text, int *out);
const char *parse_filter_type(const char *text, char *out);
const char *parse_filter_category(const char *text, char *out);
const char *parse_positive(const char *text, long long *out, const char *code);

void store_init(LedgerStore *store);
int store_find(const LedgerStore *store, int ident);
bool store_insert(LedgerStore *store, const Tx *item);
bool store_replace(LedgerStore *store, const Tx *item);
bool store_remove(LedgerStore *store, int ident, Tx *removed);
void store_restore(LedgerStore *store, const Tx *item);
int store_count(const LedgerStore *store);

void history_init(ActionHistory *history);
bool history_record_add(ActionHistory *history, int ident);
bool history_record_change(ActionHistory *history, const char *kind, const Tx *before);
bool history_undo(ActionHistory *history, ActionEntry *entry);

const char *add_transaction(LedgerStore *store, ActionHistory *history, const Tx *item);
const char *update_transaction(LedgerStore *store, ActionHistory *history, const Tx *item);
const char *delete_transaction(LedgerStore *store, ActionHistory *history, int ident);
bool apply_undo(LedgerStore *store, ActionHistory *history, ActionEntry *entry);

bool query_matches(const Tx *item, char type_filter, const char *category,
                   int start_date, int end_date);
int query_collect(const LedgerStore *store, char type_filter, const char *category,
                  int start_date, int end_date, Tx *out, int capacity);
void query_sort(Tx *items, int count);
int query_count(const LedgerStore *store, char type_filter, const char *category,
                int start_date, int end_date);

typedef struct {
    char category[MAX_CATEGORY + 1];
    long long income;
    long long expense;
    long long net;
    int count;
} CatStat;

int ranking_build(const LedgerStore *store, CatStat *out, int capacity);
void ranking_sort(CatStat *rows, int count);
int ranking_top(const LedgerStore *store, long long limit, CatStat *out, int capacity);

typedef struct {
    long long income;
    long long expense;
    long long net;
    int count;
    long long avg_expense;
    long long median_expense;
} Summary;

long long compute_median(long long *values, int count);
Summary summarize(const LedgerStore *store);
void format_summary(const Summary *summary, char *out, size_t capacity);

int split_line(char *line, char *tokens[], int capacity);

#endif

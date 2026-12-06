#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ID_MAX 24
#define CAT_MAX 16
#define NAME_SIZE 32
#define AMOUNT_LIMIT 1000000000LL
#define K_LIMIT 50LL
#define MAX_ITEMS 1024
#define MAX_BUDGETS 64
#define HISTORY_LIMIT 64
#define CATEGORY_MAX 128

typedef struct {
    char id[NAME_SIZE];
    char cat[NAME_SIZE];
    long long amount;
    long long date;
} Item;

typedef struct {
    char cat[NAME_SIZE];
    long long limit;
} Budget;

typedef struct {
    char kind[8];
    char id[NAME_SIZE];
    char cat[NAME_SIZE];
    long long amount;
    long long date;
    int had;
    long long prev;
} Record;

typedef struct {
    Item items[MAX_ITEMS];
    int item_count;
    Budget budgets[MAX_BUDGETS];
    int budget_count;
    Record history[HISTORY_LIMIT];
    int history_count;
} Store;

typedef struct {
    char cat[NAME_SIZE];
    long long total;
} CatTotal;

int tokenize_line(char *line, char *tokens[], int max_tokens);
void copy_upper(char *dst, const char *src, size_t size);
bool valid_id(const char *text);
bool valid_category(const char *text);
bool parse_amount(const char *text, long long *out);
bool parse_date(const char *text, long long *out);
bool parse_count(const char *text, long long low, long long high, long long *out);
bool leap_year(int year);
int days_in_month(int year, int month);

void store_init(Store *store);
int store_find(const Store *store, const char *eid);
bool store_has(const Store *store, const char *eid);
const Item *store_get(const Store *store, const char *eid);
void store_put(Store *store, const char *eid, const char *cat, long long amount,
               long long date);
void store_remove(Store *store, const char *eid);
int store_count(const Store *store);
long long store_total(const Store *store);
int store_category_names(const Store *store, char names[][NAME_SIZE], int max);
void store_set_budget(Store *store, const char *cat, long long limit);
bool store_has_budget(const Store *store, const char *cat);
long long store_budget_of(const Store *store, const char *cat);
void store_drop_budget(Store *store, const char *cat);

const char *cmd_add(Store *store, int argc, char *argv[]);
const char *cmd_update(Store *store, int argc, char *argv[]);
const char *cmd_del(Store *store, int argc, char *argv[]);
const char *cmd_budget(Store *store, int argc, char *argv[]);
const char *cmd_undo(Store *store, int argc, char *argv[]);

void history_push(Store *store, const Record *record);
int history_pop(Store *store, Record *out);
void apply_inverse(Store *store, const Record *record);

int sorted_items(const Store *store, int out[], int max);
void cmd_list(const Store *store, int argc, char *argv[]);
int spend_by_category(const Store *store, CatTotal out[], int max);

void cmd_rank(const Store *store, int argc, char *argv[]);

long long median_amount(const Store *store);
int distinct_dates(const Store *store);
const char *budget_status(const Store *store, const char *category, long long total);
void top_category(const Store *store, char *cat_out, long long *total_out);
long long mean_amount(const Store *store, long long grand);
void cmd_report(const Store *store);

#endif

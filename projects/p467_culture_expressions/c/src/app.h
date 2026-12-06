#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 200
#define MAX_HISTORY 100
#define MAX_TOKENS 16
#define MAX_ID 20
#define MAX_NAME 20
#define MAX_TITLE 32

typedef struct {
    char id[MAX_ID + 1];
    char culture[MAX_NAME + 1];
    char form[8];
    char title[MAX_TITLE + 1];
    int duration;
    int rating;
} Record;

typedef struct {
    Record records[MAX_RECORDS];
    int count;
} Store;

typedef struct {
    char op[8];
    bool has_before;
    Record before;
    bool has_after;
    Record after;
} Action;

typedef struct {
    Action actions[MAX_HISTORY];
    int count;
} History;

typedef struct {
    bool has_culture;
    char culture[MAX_NAME + 1];
    bool has_form;
    char form[8];
    bool has_maxdur;
    int maxdur;
    bool has_minrating;
    int minrating;
} Filters;

typedef struct {
    int count;
    int total;
    int avg;
    int median;
    int cultures;
    char top[8];
} Stats;

int tokenize(char *line, char **tokens, int max_tokens);
bool parse_uint(const char *text, int *value);
bool valid_token(const char *text, size_t limit);
bool valid_id(const char *text);
bool valid_name(const char *text);
bool valid_title(const char *text);
bool valid_form(const char *text);
int field_index(const char *text);
bool split_filter(const char *token, char *key, size_t key_size, char *value, size_t value_size);

Record *store_find(Store *store, const char *ident);
bool store_add(Store *store, const Record *record);
bool store_remove(Store *store, const char *ident);
bool store_replace(Store *store, const Record *record);

void history_record(History *history, const char *op, const Record *before, const Record *after);
bool history_undo(History *history, Store *store, char *op, size_t op_size, char *ident, size_t id_size);

const char *mutation_add(Store *store, History *history, int argc, char **argv);
const char *mutation_update(Store *store, History *history, int argc, char **argv, char *normalized, size_t size);
const char *mutation_remove(Store *store, History *history, int argc, char **argv);

const char *query_parse(int argc, char **argv, Filters *filters);
bool query_matches(const Record *record, const Filters *filters);
int query_list(const Store *store, const Filters *filters, Record *selected);

const char *ranking_parse(int argc, char **argv, char *form, size_t form_size, int *count);
int ranking_list(const Store *store, const char *form, int count, Record *selected);

Stats analytics_compute(const Store *store);
void analytics_line(const Store *store, char *output, size_t size);

void app_dispatch(int argc, char **argv, Store *store, History *history);

#endif

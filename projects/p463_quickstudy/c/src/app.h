#ifndef QUICKSTUDY_APP_H
#define QUICKSTUDY_APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ITEMS 200

typedef struct {
    char id[33];
    char title[121];
    char category[31];
    int minutes;
    int rating;
} Item;

typedef struct {
    Item *items;
    size_t count;
    size_t capacity;
} Store;

typedef struct {
    char op[16];
    char item_id[33];
    Item *items;
    size_t count;
} Snapshot;

typedef struct {
    Snapshot *entries;
    size_t count;
    size_t capacity;
} History;

extern Store g_store;
extern History g_history;

char *qs_trim(char *text);
int split_fields(char *text, char *fields[], int max_fields);
bool parse_integer(const char *text, int *value);
bool valid_token(const char *text, int limit);
bool valid_id(const char *text);
bool valid_category(const char *text);
int parse_range(const char *text, int low, int high, bool *ok);
void command_split(char *line, char *command, char *payload, size_t payload_size);

void store_reset(void);
int store_count(void);
int store_find_index(const char *item_id);
Item *store_get(const char *item_id);
bool store_insert(const Item *record);
bool store_remove_at(int index);
void store_replace_all(const Item *records, size_t count);
Item *store_export(size_t *count);

void history_clear(void);
int history_record(const char *operation, const char *item_id);
int history_depth(void);
void history_undo(void);

void do_add(const char *payload);
void do_update(const char *payload);
void do_delete(const char *payload);

bool query_matches(const Item *record, const char *needle);
void query_search(const char *payload);

int ranking_score(const Item *record);
void ranking_top(const char *payload);
int ranking_plan_compare(const void *left, const void *right);
void ranking_plan(const char *payload);

void analytics_stats(void);

#endif

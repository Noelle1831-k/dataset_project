#ifndef BUILD_ESTIMATOR_APP_H
#define BUILD_ESTIMATOR_APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 1024
#define MAX_HISTORY 2048
#define MAX_TOKENS 12
#define ID_LENGTH 32
#define OUTPUT_SIZE 65536

typedef long long ll;

typedef struct {
    char id[ID_LENGTH + 1];
    ll modules;
    ll loc;
    ll complexity;
    ll team;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int count;
    ll order;
} Store;

typedef enum {
    ACTION_ADD = 0,
    ACTION_SET = 1,
    ACTION_DEL = 2
} ActionKind;

typedef struct {
    ActionKind kind;
    char id[ID_LENGTH + 1];
    int field;
    ll old_value;
    int has_snapshot;
    Item snapshot;
} Action;

typedef struct {
    Action actions[MAX_HISTORY];
    int count;
} History;

typedef struct {
    char id[ID_LENGTH + 1];
    ll elapsed;
} RankRow;

typedef struct {
    ll compile_ms;
    ll link_ms;
    ll test_ms;
    ll raw;
    ll elapsed;
    char grade[12];
} Metrics;

int tokenize_line(char *line, char *tokens[], int max_tokens);
int parse_nonneg(const char *text, ll *value);
int parse_positive(const char *text, ll *value);
int valid_id(const char *text);
int field_index(const char *name);
int in_range(ll value, ll low, ll high);
int valid_field_value(int index, ll value);

void init_store(Store *store);
Item *find_item(Store *store, const char *id);
Item *add_item(Store *store, const char *id, ll modules, ll loc, ll complexity, ll team);
Item *restore_item(Store *store, const Item *snapshot);
int remove_item(Store *store, const char *id);
ll field_value(const Item *item, int index);
void set_field(Item *item, int index, ll value);

void cmd_add(Store *store, History *history, char *args[], int nargs, char *out, int cap);
void cmd_set(Store *store, History *history, char *args[], int nargs, char *out, int cap);
void cmd_del(Store *store, History *history, char *args[], int nargs, char *out, int cap);

void init_history(History *history);
void record_action(History *history, ActionKind kind, const char *id, int field,
                   ll old_value, const Item *snapshot);
void cmd_undo(Store *store, History *history, char *args[], int nargs, char *out, int cap);

int filter_by_limit(const Store *store, ll max_total, RankRow *rows, int cap);
ll count_above(const Store *store, ll max_total);
int ids_in_band(const Store *store, ll low, ll high, char *out, int cap);

void cmd_rank(Store *store, char *args[], int nargs, char *out, int cap);

const char *grade_for(ll elapsed);
void metrics_for(const Item *item, Metrics *metrics);
void cmd_est(Store *store, char *args[], int nargs, char *out, int cap);
ll median_of(const ll *values, int count);
void cmd_stats(Store *store, char *args[], int nargs, char *out, int cap);

#endif

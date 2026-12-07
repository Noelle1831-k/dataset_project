#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CAPACITY 500
#define NAME_LIMIT 31
#define MAX_TOKENS 12
#define HISTORY_CAPACITY 8192
#define SPEED 0
#define AGILITY 1
#define ACCURACY 2
#define TOTAL 3

#define ACTION_ADD 1
#define ACTION_SET 2
#define ACTION_DEL 3

typedef struct {
    int id;
    char name[NAME_LIMIT + 1];
    int speed;
    int agility;
    int accuracy;
} Athlete;

typedef struct {
    Athlete athletes[CAPACITY];
    int count;
} Store;

typedef struct {
    int kind;
    int athlete_id;
    int metric;
    int old_value;
    Athlete snapshot;
} Action;

typedef struct {
    Action actions[HISTORY_CAPACITY];
    int size;
} History;

typedef struct {
    Athlete athlete;
    int value;
} RankRow;

typedef struct {
    int metric;
    int count;
    int sum;
    int min;
    int max;
    int mean;
    int median;
    int above75;
} Stats;

int split_tokens(char *line, char **tokens, int max_tokens);
int parse_integer(const char *token, int *value);
int parse_bounded(const char *token, int low, int high, int *value);
int parse_metric_token(const char *token, int *metric, int allow_total);
const char *metric_name(int metric);
int metric_limit(int metric);
int valid_name(const char *name);

int athlete_total(const Athlete *athlete);
int metric_value(const Athlete *athlete, int metric);
const char *metric_field(int metric);
void store_init(Store *store);
Athlete *store_find(Store *store, int athlete_id);
const Athlete *store_find_const(const Store *store, int athlete_id);
int store_add(Store *store, const Athlete *athlete);
int store_remove(Store *store, int athlete_id);
int store_restore(Store *store, const Athlete *athlete);
Athlete *store_set(Store *store, int athlete_id, int metric, int value);

void history_init(History *history);
int history_push(History *history, int kind, int athlete_id, int metric,
                 int old_value, const Athlete *snapshot);
int history_pop(History *history, Action *action);
const char *action_name(int kind);

const char *mutation_add(Store *store, History *history, int athlete_id,
                         const char *name, int speed, int agility, int accuracy);
const char *mutation_set(Store *store, History *history, int athlete_id,
                         int metric, int value);
const char *mutation_delete(Store *store, History *history, int athlete_id);
int mutation_undo(Store *store, History *history, int *kind, int *athlete_id);

int query_list(const Store *store, int metric, int minimum, int filtered,
               Athlete *out, int max_records);
int query_by_name(const Store *store, const char *prefix, Athlete *out,
                  int max_records);
int query_page(const Athlete *records, int count, int offset, int limit,
               Athlete *out, int max_records);

int ranking_top(const Store *store, int limit, int metric, RankRow *rows,
                int max_rows);
int rank_of(const Store *store, int athlete_id, int metric);

Stats analytics_summarize(const Store *store, int metric);
void analytics_format(const Stats *stats, char *out, size_t out_size);

#endif

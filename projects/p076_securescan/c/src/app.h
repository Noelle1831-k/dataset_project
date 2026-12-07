#ifndef SECURESCAN_APP_H
#define SECURESCAN_APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MIN_ID 1
#define MAX_ID 99999
#define MAX_HASH 1000000000LL
#define MAX_RISK 100
#define MAX_TOKENS 16
#define NAME_SIZE 32
#define KIND_SIZE 8
#define ALERT_KIND_SIZE 16
#define DETAIL_SIZE 24
#define ACTION_SIZE 16

typedef struct {
    int asset_id;
    char name[NAME_SIZE];
    char kind[KIND_SIZE];
    long long risk;
    long long baseline_hash;
    long long last_hash;
    long long verify_count;
    long long drift;
    long long tampered;
    long long findings;
    long long threat_points;
    long long max_severity;
} Asset;

typedef struct {
    int alert_id;
    int asset_id;
    char kind[ALERT_KIND_SIZE];
    long long severity;
    char detail[DETAIL_SIZE];
} Alert;

typedef struct {
    Asset *assets;
    size_t asset_count;
    size_t asset_cap;
    Alert *alerts;
    size_t alert_count;
    size_t alert_cap;
    int next_alert_id;
} Store;

typedef struct {
    char action[ACTION_SIZE];
    int target_id;
    Asset *assets;
    size_t asset_count;
    Alert *alerts;
    size_t alert_count;
    int next_alert_id;
} HistoryEntry;

typedef struct {
    HistoryEntry *entries;
    size_t count;
    size_t cap;
} History;

bool space_char(char value);
int split_line(char *line, char **tokens, int max_tokens);
bool parse_int(const char *text, long long low, long long high, long long *out);
bool valid_name(const char *token);
bool valid_kind(const char *token);
bool valid_code(const char *token);

void store_init(Store *store);
void store_free(Store *store);
Asset asset_create(int asset_id, const char *name, const char *kind,
                   long long risk, long long baseline_hash);
Asset *store_find(Store *store, int asset_id);
const Asset *store_find_const(const Store *store, int asset_id);
bool store_add(Store *store, const Asset *asset);
bool store_remove(Store *store, int asset_id);
void store_add_alert(Store *store, int asset_id, const char *kind,
                     long long severity, const char *detail);
size_t store_asset_count(const Store *store);

void history_init(History *history);
void history_free(History *history);
bool history_push(History *history, const Store *store,
                  const char *action, int target_id);
void history_undo(History *history, Store *store, FILE *out);
bool history_can_undo(const History *history);
size_t history_depth(const History *history);

void mutation_add(Store *store, History *history, int argc, char **argv, FILE *out);
void mutation_scan(Store *store, History *history, int argc, char **argv, FILE *out);
void mutation_verify(Store *store, History *history, int argc, char **argv, FILE *out);
void mutation_update(Store *store, History *history, int argc, char **argv, FILE *out);
void mutation_delete(Store *store, History *history, int argc, char **argv, FILE *out);

void report_range(const Store *store, int argc, char **argv, FILE *out);
size_t matching_ids(const Store *store, const char *kind,
                    long long minimum, long long maximum);
long long analytics_score(const Asset *asset);
void report_stats(const Store *store, int argc, char **argv, FILE *out);
void report_alerts(const Store *store, int argc, char **argv, FILE *out);
int analytics_max_risk(const Store *store);

size_t ranked_assets(const Store *store, long long limit, const Asset **chosen, size_t capacity);
void report_top(const Store *store, int argc, char **argv, FILE *out);
int ranking_best_id(const Store *store);

void dispatch_command(char **tokens, int count, Store *store, History *history, FILE *out);
void run_engine(FILE *input, FILE *output);

#endif

#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define APP_MAX_NAME 33
#define APP_MAX_SHOTS 4096
#define APP_MAX_HISTORY 4096
#define APP_MAX_TOKENS 16
#define APP_MAX_PLAYERS 1024

typedef struct {
    char id[APP_MAX_NAME];
    char player[APP_MAX_NAME];
    int type;
    int distance;
    int made;
} ShotInput;

typedef struct {
    char id[APP_MAX_NAME];
    char player[APP_MAX_NAME];
    int type;
    int distance;
    int made;
    int seq;
    int used;
} Shot;

typedef struct {
    Shot shots[APP_MAX_SHOTS];
    int next_seq;
} Store;

typedef struct {
    char kind[8];
    char id[APP_MAX_NAME];
    Shot old;
} HistoryEntry;

typedef struct {
    HistoryEntry entries[APP_MAX_HISTORY];
    int top;
} History;

typedef struct {
    char player[APP_MAX_NAME];
    int attempts;
    int made;
    int points;
    int acc_bp;
} PlayerAgg;

typedef struct {
    int attempts;
    int made;
    int points;
    int distance_sum;
    int acc_bp;
    int avg_dist_x100;
    int streak;
    int zones[4][2];
} ShotStats;

int parser_tokenize(char *line, char **tokens, int max_tokens);
int parser_parse_uint(const char *token, int low, int high, int *value);
int parser_valid_name(const char *token);
int parser_parse_type(const char *token);
int parser_parse_status(const char *token);
int parser_parse_metric(const char *token);
int parser_parse_shot(char **tokens, int count, ShotInput *out);

void store_init(Store *store);
Shot *store_find(Store *store, const char *id);
const Shot *store_find_const(const Store *store, const char *id);
int store_insert(Store *store, const Shot *shot);
int store_remove(Store *store, const char *id);
int store_restore(Store *store, const Shot *shot);
int store_active_count(const Store *store);
int store_next_sequence(Store *store);
const char *type_name(int type);
int points_for_type(int type);
int zone_index(int distance);

const char *mutation_add(Store *store, History *history, const ShotInput *values);
const char *mutation_update(Store *store, History *history, const ShotInput *values);
const char *mutation_delete(Store *store, History *history, const char *id);

void history_init(History *history);
int history_record(History *history, const char *kind, const char *id, const Shot *old);
int history_pop(History *history, HistoryEntry *out);
int history_undo(Store *store, History *history, HistoryEntry *out);

int query_list(Store *store, const char *player, int status);

int analytics_collect(const Store *store, PlayerAgg *out, int max_players);
int analytics_scope_stats(const Store *store, const char *scope, ShotStats *out);
void analytics_print(const char *scope, const ShotStats *stats);

int ranking_print(Store *store, int metric, int top_n);

#endif

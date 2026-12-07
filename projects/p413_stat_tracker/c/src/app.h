#ifndef P413_APP_H
#define P413_APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>

#define MAX_ID 1000000LL
#define MAX_METRIC 1000000LL
#define MAX_NAME 32
#define MAX_ARGS 8
#define MAX_COMMAND 16

typedef struct {
    int id;
    char name[MAX_NAME + 1];
    long long goals;
    long long assists;
    long long saves;
} Player;

typedef struct {
    Player *items;
    int count;
    int capacity;
} Store;

typedef struct {
    Player *items;
    int count;
} Snapshot;

typedef struct {
    Snapshot *items;
    int count;
    int capacity;
} History;

typedef struct {
    long long goals;
    long long assists;
    long long saves;
    long long points;
} Totals;

typedef struct {
    char command[MAX_COMMAND];
    char *args[MAX_ARGS];
    int argc;
} ParsedLine;

int parse_line(char *line, ParsedLine *out, const char **error);
const char *parse_int(const char *token, long long low, long long high, long long *out);
int valid_name(const char *token);
const char *parse_metric(const char *token);

void store_init(Store *store);
void store_free(Store *store);
void store_reset(Store *store);
int store_reserve(Store *store, int needed);
int store_index(const Store *store, int player_id);
int store_add(Store *store, int player_id, const char *name,
              long long goals, long long assists, long long saves);
int store_update(Store *store, int player_id, long long goals,
                 long long assists, long long saves);
int store_remove(Store *store, int player_id);
int store_snapshot(const Store *store, Snapshot *out);
void store_restore(Store *store, const Snapshot *snapshot);

void history_init(History *history);
void history_free(History *history);
void history_clear(History *history);
int history_record(History *history, const Store *store);
int history_undo(History *history, Snapshot *out);

const char *cmd_add(Store *store, History *history, const ParsedLine *parsed);
const char *cmd_update(Store *store, History *history, const ParsedLine *parsed);
const char *cmd_delete(Store *store, History *history, const ParsedLine *parsed);
const char *cmd_init(Store *store, History *history, const ParsedLine *parsed);
const char *cmd_undo(Store *store, History *history, const ParsedLine *parsed);

long long metric_value(const Player *player, const char *metric);
void format_player(const Player *player, char *out, size_t size);
const char *cmd_query(Store *store, const ParsedLine *parsed);
const char *cmd_rank(Store *store, const ParsedLine *parsed);

Totals compute_totals(const Store *store);
const char *cmd_stats(Store *store, const ParsedLine *parsed);

const char *dispatch(Store *store, History *history,
                     const ParsedLine *parsed, int *quit);

#endif

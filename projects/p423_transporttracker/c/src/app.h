#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VEHICLES 200
#define HISTORY_LIMIT 32
#define MAX_TOKENS 16

typedef struct Vehicle {
    char id[17];
    char mode[8];
    char line[9];
    int capacity;
    int x;
    int y;
    int fare;
} Vehicle;

typedef struct Store {
    Vehicle items[MAX_VEHICLES];
    int count;
} Store;

typedef struct Entry {
    char action[8];
    Vehicle vehicle;
    int has_vehicle;
} Entry;

typedef struct History {
    Entry entries[HISTORY_LIMIT];
    int depth;
} History;

typedef struct Ranked {
    Vehicle vehicle;
    int distance;
    int score;
} Ranked;

typedef struct Tokens {
    char *items[MAX_TOKENS];
    int count;
} Tokens;

/* parser.c */
void tokens_split(char *line, Tokens *out);
int parse_int_token(const char *token, int upper, int *out);
bool valid_id(const char *token);
bool valid_line(const char *token);
bool valid_mode(const char *token, bool allow_any);

/* store.c */
void store_init(Store *store);
int store_count(const Store *store);
bool store_full(const Store *store);
Vehicle *store_get(Store *store, const char *identifier);
bool store_add(Store *store, const Vehicle *vehicle);
bool store_replace(Store *store, const Vehicle *vehicle);
bool store_remove(Store *store, const char *identifier, Vehicle *out);
void store_sorted(const Store *store, Vehicle *out, int *out_count);

/* mutations.c */
void cmd_add(Store *store, History *history, Tokens *tokens);
void cmd_update(Store *store, History *history, Tokens *tokens);
void cmd_delete(Store *store, History *history, Tokens *tokens);

/* history.c */
void history_init(History *history);
int history_depth(const History *history);
bool history_record(History *history, const char *action, const Vehicle *vehicle);
void cmd_undo(Store *store, History *history);

/* query.c */
long long squared_distance(const Vehicle *vehicle, int xpos, int ypos);
int manhattan_distance(int x1, int y1, int x2, int y2);
int integer_sqrt(long long value);
bool matches_mode(const Vehicle *vehicle, const char *mode);
int filter_mode(const Store *store, const char *mode, Vehicle *out);
int count_lines(const Store *store);

/* ranking.c */
int rank_options(const Store *store, int xpos, int ypos, const char *mode, Ranked *out);
void cmd_rank(Store *store, Tokens *tokens);
void cmd_trip(Store *store, Tokens *tokens);

/* analytics.c */
void cmd_stats(Store *store);

/* main.c */
void dispatch(Tokens *tokens, Store *store, History *history);

#endif

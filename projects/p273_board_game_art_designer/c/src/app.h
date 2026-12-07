#ifndef ART_STUDIO_APP_H
#define ART_STUDIO_APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ASSETS 128
#define MAX_HISTORY 1024
#define MAX_TOKENS 16
#define MAX_NAME 32
#define MAX_ID 1000000LL

typedef struct {
    int id;
    char kind[8];
    char name[33];
    int palette;
    int complexity;
    int layer;
} Asset;

typedef struct {
    Asset items[MAX_ASSETS];
    int count;
} State;

typedef struct {
    State *frames;
    int count;
    int capacity;
} History;

typedef struct {
    char *items[MAX_TOKENS];
    int count;
} Tokens;

typedef struct {
    int id;
    char kind[8];
    char name[33];
    int palette;
    int complexity;
    int layer;
} AddArgs;

typedef struct {
    int id;
    int palette;
    int complexity;
    int layer;
} UpdateArgs;

typedef struct {
    char kind[8];
    int low;
    int high;
} QueryArgs;

typedef struct {
    char kind[8];
    int limit;
} RankArgs;

void tokenize_line(char *line, Tokens *tokens);
bool parse_int(const char *text, long long *value);
bool in_range(long long value, long long low, long long high);
bool normalize_kind(const char *text, char *out);
bool valid_name(const char *text);
const char *parse_add(const Tokens *tokens, AddArgs *out);
const char *parse_update(const Tokens *tokens, UpdateArgs *out);
const char *parse_query(const Tokens *tokens, QueryArgs *out);
const char *parse_rank(const Tokens *tokens, RankArgs *out);
const char *parse_undo(const Tokens *tokens, long long *count);

void store_init(State *state);
int store_count(const State *state);
int store_index(const State *state, int id);
bool store_contains(const State *state, int id);
const Asset *store_get(const State *state, int id);
bool store_insert(State *state, const Asset *asset);
void store_remove(State *state, int id);
void state_copy(State *target, const State *source);

bool history_init(History *history);
bool history_empty(const History *history);
int history_size(const History *history);
void history_push(History *history, const State *snapshot);
bool history_pop(History *history, State *out);
void history_free(History *history);

void add_asset(State *store, History *history, const Tokens *tokens);
void update_asset(State *store, History *history, const Tokens *tokens);
void delete_asset(State *store, History *history, const Tokens *tokens);
void undo_commands(State *store, History *history, const Tokens *tokens);

int asset_score(const Asset *asset);
int asset_compare_values(const void *left, const void *right);
bool asset_matches(const Asset *asset, const char *kind, int low, int high);
void query_assets(State *store, const Tokens *tokens);
void rank_assets(State *store, const Tokens *tokens);

int median_value(int *values, int count);
void stats_command(State *store, const Tokens *tokens);

#endif

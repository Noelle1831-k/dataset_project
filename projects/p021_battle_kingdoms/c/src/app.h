#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KINGDOMS 256
#define MAX_HISTORY 64
#define MAX_ID 32
#define MAX_NAME 32
#define MAX_TERRAIN 16
#define MAX_TOKENS 16
#define TOKEN_LEN 64

typedef long long ll;

typedef struct {
    char id[MAX_ID];
    char name[MAX_NAME];
    char terrain[MAX_TERRAIN];
    ll gold;
    ll food;
    ll wood;
    ll army;
    ll farms;
    ll mines;
    ll mills;
    ll barracks;
    ll prestige;
    int alive;
} Kingdom;

typedef struct {
    char id[MAX_ID];
    Kingdom state;
} SnapshotRow;

typedef struct {
    SnapshotRow rows[MAX_KINGDOMS];
    int count;
    ll tick;
    ll battles;
    ll conquests;
} Snapshot;

typedef struct {
    Kingdom items[MAX_KINGDOMS];
    int count;
    ll tick;
    ll battles;
    ll conquests;
} Store;

typedef struct {
    Snapshot frames[MAX_HISTORY];
    int count;
    ll recorded;
} History;

typedef struct {
    char items[MAX_TOKENS][TOKEN_LEN];
    int count;
} Tokens;

void parser_tokenize(const char *line, Tokens *out);
int parser_parse_int(const char *text, ll *out);
int parser_parse_enum(const char *text, const char *const *allowed, int n, char *out);
int parser_valid_name(const char *text);

ll kingdom_score(const Kingdom *kingdom);
ll kingdom_defense(const Kingdom *kingdom);
bool terrain_valid(const char *terrain);
void terrain_mods(const char *terrain, ll mods[5]);
bool building_kind(const char *kind);
void build_cost(const char *kind, ll *gold, ll *wood);
bool unit_kind(const char *unit);
void unit_cost(const char *unit, ll *gold, ll *food, ll *wood, ll *strength);

int store_lower_bound(const Store *store, const char *id);
Kingdom *store_find(Store *store, const char *id);
const Kingdom *store_find_const(const Store *store, const char *id);
int store_put(Store *store, const Kingdom *kingdom);
void store_capture(const Store *store, Snapshot *snap);
void store_restore(Store *store, const Snapshot *snap);

const char *mutations_add(Store *store, const char *id, const char *name, const char *terrain,
                          ll gold, ll food, ll wood, ll army);
const char *mutations_build(Store *store, const char *id, const char *kind, ll count);
const char *mutations_train(Store *store, const char *id, const char *unit, ll units);
const char *mutations_battle(Store *store, const char *attacker_id, const char *defender_id, ll units);
const char *mutations_tick(Store *store, ll turns);

void history_push(History *history, const Snapshot *snap);
const char *history_undo(History *history, Store *store, ll steps);
int history_depth(const History *history);
ll history_total(const History *history);

const char *query_detail(const Kingdom *kingdom);
const char *query_state(const Store *store, const char *id, bool with_id);
ll query_terrain_count(const Store *store, const char *terrain);
bool query_richest(const Store *store, const char *key, ll *value, char *id_out);

int ranking_compare(const Kingdom *left, const Kingdom *right);
const char *ranking_rank(const Store *store, ll limit);
const Kingdom *ranking_leader(const Store *store);

ll analytics_median(ll *values, int count);
const char *analytics_stats(const Store *store, ll undo_depth, ll undo_total);

#endif

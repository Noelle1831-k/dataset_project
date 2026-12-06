#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STRUCTURES 128
#define MAX_HISTORY 64
#define MAX_LEVEL 5
#define MAX_RESOURCE 999999
#define MAX_STEP 50
#define MAX_TOKENS 6
#define MAX_TOKEN_LEN 64

typedef struct {
    int id;
    int type;
    int level;
} Structure;

typedef struct {
    int initialized;
    char planet[16];
    int tick;
    int pop;
    int metal;
    int energy;
    int food;
    int science;
    int alerts;
    int next_id;
    Structure structures[MAX_STRUCTURES];
    int structure_count;
} State;

typedef struct {
    int capacity_bonus;
    int mine_bonus;
    int solar_bonus;
    int farm_bonus;
    int metal;
    int energy;
    int food;
    int science;
    int pop;
} PlanetConfig;

typedef struct {
    int metal;
    int energy;
    int food;
    int science;
    int energy_cost;
    int food_cost;
} Rates;

typedef struct {
    int count;
    int levels;
    int capacity;
    int mean;
    int median;
    char dominant[8];
    int score;
} Stats;

typedef struct {
    char action[16];
    State snapshot;
} HistoryEntry;

typedef struct {
    HistoryEntry entries[MAX_HISTORY];
    int count;
} History;

typedef struct {
    char items[MAX_TOKENS][MAX_TOKEN_LEN];
    int count;
    int overflow;
} Tokens;

int tokenize_line(const char *line, Tokens *tokens);
void normalize_word(const char *text, char *out, size_t capacity);
int parse_integer(const char *text, int *value);
int type_index(const char *name);
const char *type_name(int type_id);
int is_planet(const char *name);

void create_state(State *state, const char *planet);
PlanetConfig planet_config(const char *planet);
int base_cost(int type_id, int resource);
Structure *find_structure(State *state, int structure_id);
int total_capacity(const State *state);
int clamp_resource(int value);

const char *mutate_build(State *state, int type_id);
const char *mutate_upgrade(State *state, int structure_id);
const char *mutate_demolish(State *state, int structure_id);
void advance_state(State *state, int ticks);

void history_record(History *history, const State *state, const char *action);
int history_undo(History *history, char *action, State *restored);
void history_clear(History *history);

int ordered_ids(const State *state, int *ids);
int list_type_ids(const State *state, int type_id, int *ids);
Structure *lookup_structure(State *state, int structure_id);
void format_structure(const Structure *item, char *out, size_t capacity);
void format_rank(const Structure *item, int rank, char *out, size_t capacity);
void format_state_line(const State *state, char *out, size_t capacity);
void format_stats_line(const State *state, char *out, size_t capacity);

int weight_for_type(int type_id);
int structure_score(const Structure *item);
int rank_structures(const State *state, int *ids);

Rates compute_rates(const State *state);
Stats compute_stats(const State *state);

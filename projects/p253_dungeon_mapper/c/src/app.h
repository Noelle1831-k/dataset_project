#ifndef DUNGEON_APP_H
#define DUNGEON_APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TILES 64
#define MAX_EDGES 256
#define MAX_HISTORY 40
#define MAX_DIM 50
#define MAX_ID 13
#define MAX_TOKEN 32
#define MAX_TOKENS 24
#define MAX_OUTPUT 2048

typedef struct {
    char id[MAX_ID];
    int kind;
    int x;
    int y;
    int value;
} Tile;

typedef struct {
    char first[MAX_ID];
    char second[MAX_ID];
} Edge;

typedef struct {
    int ready;
    int w;
    int h;
    Tile tiles[MAX_TILES];
    int tile_count;
    Edge edges[MAX_EDGES];
    int edge_count;
} MapState;

typedef struct {
    MapState current;
    MapState history[MAX_HISTORY];
    int history_count;
} State;

typedef struct {
    const char *id;
    const Tile *tile;
} TileRef;

typedef struct {
    char id[MAX_ID];
    int points;
} RankItem;

int split_line(const char *line, char tokens[][MAX_TOKEN], int max_tokens);
const char *parse_int(const char *token, int *out);
int valid_id(const char *token);
const char *parse_kind(const char *token, int *out);
const char *kind_name(int kind);

void state_init(State *state);
const char *ensure_ready(const State *state);
void init_state(State *state, int w, int h);
Tile *find_tile(State *state, const char *tile_id);
int position_owner(const State *state, int x, int y);
void snapshot_map(const State *state, MapState *snap);
void restore_map(State *state, const MapState *snap);

const char *add_tile(State *state, const char *tile_id, int kind, int x, int y, int value);
const char *edit_tile(State *state, const char *tile_id, int x, int y, int value);
const char *delete_tile(State *state, const char *tile_id);
const char *link_tiles(State *state, const char *first, const char *second);

int history_record(State *state);
const char *undo(State *state);
int history_depth(const State *state);

const char *filter_tiles(State *state, int kind, TileRef *refs, int *count);
const char *component_stats(State *state, int *components, int *largest);

int tile_points(const Tile *tile);
const char *rank_tiles(State *state, int k, int kind, RankItem *items, int *count);
const char *format_top(State *state, int k, int kind, char *output, size_t size);

const char *score_report(State *state, char *output, size_t size);
const char *stats_report(State *state, char *output, size_t size);

#endif

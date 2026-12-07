#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_TILES 256
#define HISTORY_LIMIT 1024
#define TOKEN_LIMIT 32

typedef struct {
    int id;
    int x;
    int y;
    int w;
    int h;
    int rot;
    int border;
} Tile;

typedef struct {
    int active;
    int width;
    int height;
    int background;
    int count;
    Tile tiles[MAX_TILES];
} Store;

enum {
    HISTORY_PLACE_NEW = 1,
    HISTORY_PLACE_UPDATE = 2,
    HISTORY_REMOVE = 3
};

typedef struct {
    int kind;
    int tile_id;
    int has_tile;
    Tile tile;
} HistoryRecord;

typedef struct {
    int count;
    HistoryRecord records[HISTORY_LIMIT];
} History;

int parse_integer(const char *token, long long *value);
int tokenize_line(char *line, char **tokens, int max_tokens);
int read_values(char **tokens, int token_count, int first, int count,
                long long *values);

int store_has_canvas(const Store *store);
void store_reset(Store *store, int width, int height, int background);
Tile *store_find(Store *store, int tile_id);
const Tile *store_find_const(const Store *store, int tile_id);
int store_insert(Store *store, const Tile *tile);
int store_replace(Store *store, const Tile *tile);
int store_erase(Store *store, int tile_id);
void store_all_tiles(const Store *store, Tile *out, int *out_count);
void effective_size(const Tile *tile, long long *outer_width,
                    long long *outer_height);
long long tile_area(const Tile *tile);
void tile_footprint(const Tile *tile, long long *left, long long *top,
                    long long *right, long long *bottom);

void history_clear(History *history);
void history_record_place_new(History *history, int tile_id);
void history_record_place_update(History *history, int tile_id,
                                 const Tile *previous);
void history_record_remove(History *history, int tile_id,
                           const Tile *previous);
void history_undo(Store *store, History *history, char *out, size_t out_size);

void command_reset(Store *store, History *history, char **tokens,
                   int token_count, char *out, size_t out_size);
void command_place(Store *store, History *history, char **tokens,
                   int token_count, char *out, size_t out_size);
void command_remove(Store *store, History *history, char **tokens,
                    int token_count, char *out, size_t out_size);
void command_show(Store *store, char **tokens, int token_count,
                  char *out, size_t out_size);
void command_top(Store *store, char **tokens, int token_count,
                 char *out, size_t out_size);
void command_stats(Store *store, char *out, size_t out_size);

void dispatch(Store *store, History *history, char **tokens, int token_count,
              char *out, size_t out_size);

#endif

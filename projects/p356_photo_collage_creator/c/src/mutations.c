#include "app.h"

void command_reset(Store *store, History *history, char **tokens,
                   int token_count, char *out, size_t out_size) {
    if (token_count != 4) {
        snprintf(out, out_size, "ERR ARG");
        return;
    }
    long long values[3];
    if (!read_values(tokens, token_count, 1, 3, values)) {
        snprintf(out, out_size, "ERR ARG");
        return;
    }
    long long width = values[0];
    long long height = values[1];
    long long background = values[2];
    if (width < 1 || width > 100000) {
        snprintf(out, out_size, "ERR RANGE");
        return;
    }
    if (height < 1 || height > 100000) {
        snprintf(out, out_size, "ERR RANGE");
        return;
    }
    if (background < 0 || background > 16777215) {
        snprintf(out, out_size, "ERR RANGE");
        return;
    }
    history_clear(history);
    store_reset(store, (int)width, (int)height, (int)background);
    snprintf(out, out_size, "OK RESET %lld %lld %lld", width, height, background);
}

void command_place(Store *store, History *history, char **tokens,
                   int token_count, char *out, size_t out_size) {
    if (!store_has_canvas(store)) {
        snprintf(out, out_size, "ERR NO_CANVAS");
        return;
    }
    if (token_count != 8) {
        snprintf(out, out_size, "ERR ARG");
        return;
    }
    long long values[7];
    if (!read_values(tokens, token_count, 1, 7, values)) {
        snprintf(out, out_size, "ERR ARG");
        return;
    }
    long long tile_id = values[0];
    long long x = values[1];
    long long y = values[2];
    long long width = values[3];
    long long height = values[4];
    long long rotation = values[5];
    long long border = values[6];
    if (tile_id < 1 || tile_id > 999999) {
        snprintf(out, out_size, "ERR RANGE");
        return;
    }
    if (x < 0 || x > 100000 || y < 0 || y > 100000) {
        snprintf(out, out_size, "ERR RANGE");
        return;
    }
    if (width < 1 || width > 20000 || height < 1 || height > 20000) {
        snprintf(out, out_size, "ERR RANGE");
        return;
    }
    if (rotation < 0 || rotation > 359 || rotation % 90 != 0) {
        snprintf(out, out_size, "ERR RANGE");
        return;
    }
    if (border < 0 || border > 64) {
        snprintf(out, out_size, "ERR RANGE");
        return;
    }
    Tile tile;
    tile.id = (int)tile_id;
    tile.x = (int)x;
    tile.y = (int)y;
    tile.w = (int)width;
    tile.h = (int)height;
    tile.rot = (int)rotation;
    tile.border = (int)border;
    long long outer_width = 0;
    long long outer_height = 0;
    effective_size(&tile, &outer_width, &outer_height);
    if (x + outer_width > (long long)store->width ||
        y + outer_height > (long long)store->height) {
        snprintf(out, out_size, "ERR BOUNDS");
        return;
    }
    Tile *previous = store_find(store, tile.id);
    if (previous == NULL) {
        if (store->count >= MAX_TILES) {
            snprintf(out, out_size, "ERR CAPACITY");
            return;
        }
        history_record_place_new(history, tile.id);
        store_insert(store, &tile);
        snprintf(out, out_size, "OK PLACE %d NEW", tile.id);
        return;
    }
    history_record_place_update(history, tile.id, previous);
    store_replace(store, &tile);
    snprintf(out, out_size, "OK PLACE %d UPDATE", tile.id);
}

void command_remove(Store *store, History *history, char **tokens,
                    int token_count, char *out, size_t out_size) {
    if (!store_has_canvas(store)) {
        snprintf(out, out_size, "ERR NO_CANVAS");
        return;
    }
    if (token_count != 2) {
        snprintf(out, out_size, "ERR ARG");
        return;
    }
    long long raw_id = 0;
    if (!parse_integer(tokens[1], &raw_id)) {
        snprintf(out, out_size, "ERR ARG");
        return;
    }
    if (raw_id < 1 || raw_id > 999999) {
        snprintf(out, out_size, "ERR RANGE");
        return;
    }
    Tile *tile = store_find(store, (int)raw_id);
    if (tile == NULL) {
        snprintf(out, out_size, "ERR NOT_FOUND");
        return;
    }
    history_record_remove(history, (int)raw_id, tile);
    store_erase(store, (int)raw_id);
    snprintf(out, out_size, "OK REMOVE %lld", raw_id);
}

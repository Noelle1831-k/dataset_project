#include "app.h"

static void format_item(const Tile *tile, char *buffer, size_t buffer_size) {
    long long outer_width = 0;
    long long outer_height = 0;
    effective_size(tile, &outer_width, &outer_height);
    long long area = outer_width * outer_height;
    snprintf(buffer, buffer_size, "ITEM %d %d %d %d %d %d %d %lld %lld %lld",
             tile->id, tile->x, tile->y, tile->w, tile->h, tile->rot,
             tile->border, outer_width, outer_height, area);
}

static void append_item(char *out, size_t out_size, size_t *used,
                        const Tile *tile) {
    char item[160];
    format_item(tile, item, sizeof(item));
    size_t needed = strlen(item);
    if (*used + needed + 1 < out_size) {
        out[*used] = '\n';
        *used += 1;
        memcpy(out + *used, item, needed);
        *used += needed;
        out[*used] = '\0';
    }
}

static void show_one(Store *store, char **tokens, int token_count,
                     char *out, size_t out_size) {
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
    const Tile *tile = store_find_const(store, (int)raw_id);
    if (tile == NULL) {
        snprintf(out, out_size, "ERR NOT_FOUND");
        return;
    }
    format_item(tile, out, out_size);
}

static void show_all(Store *store, char **tokens, int token_count,
                     char *out, size_t out_size) {
    if (!store_has_canvas(store)) {
        snprintf(out, out_size, "ERR NO_CANVAS");
        return;
    }
    if (token_count != 2 && token_count != 3) {
        snprintf(out, out_size, "ERR ARG");
        return;
    }
    long long minimum = 0;
    if (token_count == 3) {
        if (!parse_integer(tokens[2], &minimum)) {
            snprintf(out, out_size, "ERR ARG");
            return;
        }
        if (minimum < 0 || minimum > 1000000000) {
            snprintf(out, out_size, "ERR RANGE");
            return;
        }
    }
    Tile tiles[MAX_TILES];
    Tile selected[MAX_TILES];
    int tile_count = 0;
    store_all_tiles(store, tiles, &tile_count);
    int selected_count = 0;
    int index = 0;
    while (index < tile_count) {
        if (tile_area(&tiles[index]) >= minimum) {
            selected[selected_count] = tiles[index];
            selected_count += 1;
        }
        index += 1;
    }
    snprintf(out, out_size, "LIST %d", selected_count);
    size_t used = strlen(out);
    index = 0;
    while (index < selected_count) {
        append_item(out, out_size, &used, &selected[index]);
        index += 1;
    }
}

void command_show(Store *store, char **tokens, int token_count,
                  char *out, size_t out_size) {
    if (token_count < 2) {
        snprintf(out, out_size, "ERR ARG");
        return;
    }
    if (strcmp(tokens[1], "ALL") == 0) {
        show_all(store, tokens, token_count, out, out_size);
        return;
    }
    show_one(store, tokens, token_count, out, out_size);
}

#include "app.h"

typedef struct {
    long long area;
    int id;
    long long outer_width;
    long long outer_height;
} RankRow;

static int compare_rows(const void *left, const void *right) {
    const RankRow *a = (const RankRow *)left;
    const RankRow *b = (const RankRow *)right;
    if (a->area < b->area) {
        return 1;
    }
    if (a->area > b->area) {
        return -1;
    }
    if (a->id < b->id) {
        return -1;
    }
    if (a->id > b->id) {
        return 1;
    }
    return 0;
}

void command_top(Store *store, char **tokens, int token_count,
                 char *out, size_t out_size) {
    if (!store_has_canvas(store)) {
        snprintf(out, out_size, "ERR NO_CANVAS");
        return;
    }
    if (token_count != 2 && token_count != 3) {
        snprintf(out, out_size, "ERR ARG");
        return;
    }
    long long limit = 0;
    if (!parse_integer(tokens[1], &limit)) {
        snprintf(out, out_size, "ERR ARG");
        return;
    }
    if (limit < 0 || limit > 256) {
        snprintf(out, out_size, "ERR RANGE");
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
    int tile_count = 0;
    store_all_tiles(store, tiles, &tile_count);
    RankRow rows[MAX_TILES];
    int row_count = 0;
    int index = 0;
    while (index < tile_count) {
        long long area = tile_area(&tiles[index]);
        if (area >= minimum) {
            rows[row_count].area = area;
            rows[row_count].id = tiles[index].id;
            effective_size(&tiles[index], &rows[row_count].outer_width,
                           &rows[row_count].outer_height);
            row_count += 1;
        }
        index += 1;
    }
    qsort(rows, (size_t)row_count, sizeof(RankRow), compare_rows);
    int visible = row_count;
    if ((long long)visible > limit) {
        visible = (int)limit;
    }
    snprintf(out, out_size, "TOP %d", visible);
    size_t used = strlen(out);
    index = 0;
    while (index < visible) {
        char line[128];
        snprintf(line, sizeof(line), "\nRANK %d %d %lld %lld %lld",
                 index + 1, rows[index].id, rows[index].area,
                 rows[index].outer_width, rows[index].outer_height);
        size_t length = strlen(line);
        if (used + length + 1 < out_size) {
            memcpy(out + used, line, length + 1);
            used += length;
        }
        index += 1;
    }
}

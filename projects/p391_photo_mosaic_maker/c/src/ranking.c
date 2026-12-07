#include "app.h"

static int compare_rank_rows(const void *left, const void *right) {
    const RankRow *a = (const RankRow *)left;
    const RankRow *b = (const RankRow *)right;
    if (a->area != b->area) {
        return a->area > b->area ? -1 : 1;
    }
    if (a->focus != b->focus) {
        return a->focus > b->focus ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

int build_ranking(const Canvas *canvas, int limit, RankRow rows[MAX_TILES]) {
    int total = covered_total(canvas);
    int count = 0;
    for (int slot = 1; slot <= canvas->tile_count; slot += 1) {
        int area = tile_area(canvas, slot);
        if (area <= 0) {
            continue;
        }
        Tile *tile = (Tile *)&canvas->tiles[slot - 1];
        strcpy(rows[count].id, tile->id);
        rows[count].area = area;
        rows[count].focus = tile->focus;
        rows[count].share = total > 0 ? (10000 * area) / total : 0;
        count += 1;
    }
    qsort(rows, (size_t)count, sizeof(RankRow), compare_rank_rows);
    return count < limit ? count : limit;
}

void command_rank(Engine *engine, char tokens[MAX_TOKENS][TOKEN_MAX], int count, Output *out) {
    if (!engine->active) {
        output_add(out, "ERR NO_CANVAS");
        return;
    }
    if (count != 2) {
        output_add(out, "ERR SYNTAX");
        return;
    }
    int limit = 0;
    char error[16];
    if (!parse_integer(tokens[1], 1, 512, &limit, error)) {
        output_add(out, "ERR %s", error);
        return;
    }
    RankRow rows[MAX_TILES];
    int shown = build_ranking(&engine->canvas, limit, rows);
    output_add(out, "OK RANK %d", shown);
    for (int index = 0; index < shown; index += 1) {
        output_add(out, "R%d %s %d %d %d", index + 1, rows[index].id, rows[index].area,
            rows[index].focus, rows[index].share);
    }
}

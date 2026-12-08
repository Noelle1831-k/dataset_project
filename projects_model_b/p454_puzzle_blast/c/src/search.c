#include "common.h"

typedef struct {
    int color;
    i64 cleared;
} RankItem;

static int srch_compare_rank(const void *left, const void *right) {
    const RankItem *a = (const RankItem *)left;
    const RankItem *b = (const RankItem *)right;
    if (a->cleared != b->cleared) {
        return a->cleared > b->cleared ? -1 : 1;
    }
    if (a->color != b->color) {
        return a->color < b->color ? -1 : 1;
    }
    return 0;
}

StatusCode srch_filter(const GameState *state, int color, char *out, size_t cap) {
    if (!dom_valid_color(color, state->colors)) {
        return ST_BOUNDS;
    }
    Registry reg;
    reg_init(&reg, (GameState *)state);
    i64 count = reg_count_color(&reg, color);
    snprintf(out, cap, "FILTER color=%d count=%lld pct=%lld cleared=%lld",
             color, count, reg_basis_points(&reg, count),
             reg_cleared(&reg, color));
    return ST_OK;
}

StatusCode srch_cell(const GameState *state, i64 x, i64 y, char *out, size_t cap) {
    if (x < 0 || x >= state->width || y < 0 || y >= state->height) {
        return ST_BOUNDS;
    }
    int ix = (int)x;
    int iy = (int)y;
    snprintf(out, cap, "CELL x=%lld y=%lld color=%d",
             x, y, state->board[iy * state->width + ix]);
    return ST_OK;
}

int srch_rank(const GameState *state, int limit,
              char out[SRCH_MAX_LINES][SRCH_LINE_LEN]) {
    if (limit < 1 || limit > state->colors) {
        return -1;
    }
    RankItem items[6];
    int count = 0;
    for (int color = 1; color <= state->colors; color += 1) {
        items[count].color = color;
        items[count].cleared = state->cleared[color];
        count += 1;
    }
    qsort(items, (size_t)count, sizeof(RankItem), srch_compare_rank);
    int line_count = 0;
    snprintf(out[line_count], SRCH_LINE_LEN, "RANK k=%d", limit);
    line_count += 1;
    for (int index = 0; index < limit; index += 1) {
        snprintf(out[line_count], SRCH_LINE_LEN,
                 "RANKROW pos=%d color=%d cleared=%lld",
                 index + 1, items[index].color, items[index].cleared);
        line_count += 1;
    }
    return line_count;
}

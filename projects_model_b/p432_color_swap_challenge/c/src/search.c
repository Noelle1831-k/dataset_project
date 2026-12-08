#include "common.h"

int srch_filter(const Board *board, int color, CellPos *out, int capacity) {
    int count = 0;
    int x;
    int y;
    for (y = 0; y < board->height; ++y) {
        for (x = 0; x < board->width; ++x) {
            if (dom_get(board, x, y) == color && count < capacity) {
                out[count].x = x;
                out[count].y = y;
                out[count].color = color;
                ++count;
            }
        }
    }
    return count;
}

static int srch_rank_compare(const void *left, const void *right) {
    const ColorRank *first = (const ColorRank *)left;
    const ColorRank *second = (const ColorRank *)right;
    if (first->count < second->count) {
        return 1;
    }
    if (first->count > second->count) {
        return -1;
    }
    if (first->color < second->color) {
        return -1;
    }
    if (first->color > second->color) {
        return 1;
    }
    return 0;
}

int srch_leaderboard(const Board *board, ColorRank *out, int capacity) {
    int64_t counts[COLOR_COUNT] = {0, 0, 0, 0, 0, 0};
    ColorRank ranked[COLOR_COUNT];
    int ranked_count = 0;
    int index;
    int total;
    for (index = 0; index < board->width * board->height; ++index) {
        int value = board->cells[index];
        if (value >= 1 && value <= COLOR_COUNT) {
            ++counts[value - 1];
        }
    }
    for (index = 0; index < COLOR_COUNT; ++index) {
        if (counts[index] > 0) {
            ranked[ranked_count].color = index + 1;
            ranked[ranked_count].count = counts[index];
            ++ranked_count;
        }
    }
    qsort(ranked, (size_t)ranked_count, sizeof(ColorRank), srch_rank_compare);
    total = ranked_count < capacity ? ranked_count : capacity;
    for (index = 0; index < total; ++index) {
        out[index] = ranked[index];
    }
    return total;
}

int srch_column_loads(const Board *board, int64_t *out, int capacity) {
    int x;
    int filled = 0;
    for (x = 0; x < board->width; ++x) {
        int y;
        int64_t occupied = 0;
        for (y = 0; y < board->height; ++y) {
            if (dom_get(board, x, y) != 0) {
                ++occupied;
            }
        }
        if (filled < capacity) {
            out[filled] = occupied;
            ++filled;
        }
    }
    return filled;
}

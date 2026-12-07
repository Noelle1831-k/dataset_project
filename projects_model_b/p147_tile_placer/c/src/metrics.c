#include "common.h"

static int compare_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return a < b ? -1 : (a > b ? 1 : 0);
}

int64_t met_median(int64_t values[], int count) {
    int middle;
    if (count <= 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(int64_t), compare_i64);
    middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

void met_player_tiles(const Registry *reg, int pid, char *buffer, size_t size) {
    int counts[5] = {0, 0, 0, 0, 0};
    int index;
    if (pid >= 1 && pid <= reg->player_count) {
        for (index = 0; index < 5; ++index) {
            counts[index] = reg->players[pid - 1].tile_counts[index];
        }
    }
    dom_tile_text(counts, buffer, size);
}

void met_format_board(const Registry *reg, char *buffer, size_t size) {
    snprintf(buffer, size,
             "BOARD rows=%d cols=%d filled=%d placements=%" PRId64
             " removals=%" PRId64 " rollbacks=%" PRId64
             " turn=%d target=%" PRId64,
             reg->rows, reg->cols, reg_filled(reg), reg->placements,
             reg->removals, reg->rollbacks, reg->turn, reg->target);
}

void met_format_metrics(const Registry *reg, char *buffer, size_t size) {
    int64_t scores[MAX_PLAYERS];
    int counts[5] = {0, 0, 0, 0, 0};
    int64_t total = 0;
    int64_t best = 0;
    int64_t mean = 0;
    int64_t median;
    char tiles[128];
    int pid;
    int row;
    int col;
    for (pid = 1; pid <= reg->player_count; ++pid) {
        scores[pid - 1] = reg->players[pid - 1].score;
        total += scores[pid - 1];
    }
    if (reg->player_count > 0) {
        mean = total / reg->player_count;
    }
    median = met_median(scores, reg->player_count);
    for (row = 0; row < reg->rows; ++row) {
        for (col = 0; col < reg->cols; ++col) {
            const Cell *slot = &reg->board[row][col];
            if (slot->occupied && slot->placement.points > best) {
                best = slot->placement.points;
            }
        }
    }
    for (pid = 0; pid < 5; ++pid) {
        counts[pid] = (int)reg->tile_counts[pid];
    }
    dom_tile_text(counts, tiles, sizeof(tiles));
    snprintf(buffer, size,
             "METRICS total=%" PRId64 " mean=%" PRId64 " median=%" PRId64
             " best=%" PRId64 " tiles=%s",
             total, mean, median, best, tiles);
}

void met_format_player(const Registry *reg, int pid, char *buffer, size_t size) {
    const PlayerState *state = &reg->players[pid - 1];
    char tiles[128];
    met_player_tiles(reg, pid, tiles, sizeof(tiles));
    snprintf(buffer, size,
             "PLAYER id=%d score=%" PRId64 " placements=%d best=%" PRId64
             " tiles=%s",
             state->pid, state->score, state->placements, state->best, tiles);
}

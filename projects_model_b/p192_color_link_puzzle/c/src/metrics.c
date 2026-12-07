#include "common.h"

static int compare_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return a < b ? -1 : (a > b ? 1 : 0);
}

Stats met_compute(const Link *links, int count) {
    Stats stats;
    memset(&stats, 0, sizeof(stats));
    stats.count = count;
    if (count == 0) {
        snprintf(stats.best_id, sizeof(stats.best_id), "NONE");
        return stats;
    }
    int64_t scores[MAX_LINKS];
    int64_t total = 0;
    for (int i = 0; i < count; ++i) {
        scores[i] = links[i].score;
        total += links[i].score;
    }
    stats.mean = total / count;
    qsort(scores, (size_t)count, sizeof(int64_t), compare_i64);
    stats.median = (scores[(count - 1) / 2] + scores[count / 2]) / 2;
    int p90_index = ((count - 1) * 90 + 99) / 100;
    stats.p90 = scores[p90_index];
    int64_t squares = 0;
    for (int i = 0; i < count; ++i) {
        int64_t diff = scores[i] - stats.mean;
        squares += diff * diff;
    }
    stats.spread = squares / count;
    for (int i = 0; i < count; ++i) {
        int64_t diff = scores[i] - stats.mean;
        if (diff > 0 && diff * diff > 4 * stats.spread) stats.outliers += 1;
    }
    int best = 0;
    for (int i = 1; i < count; ++i) {
        if (links[i].score > links[best].score ||
            (links[i].score == links[best].score && links[i].size > links[best].size) ||
            (links[i].score == links[best].score && links[i].size == links[best].size &&
             links[i].seq < links[best].seq)) {
            best = i;
        }
    }
    snprintf(stats.best_id, sizeof(stats.best_id), "%s", links[best].id);
    stats.best_score = links[best].score;
    return stats;
}

void met_format_eval(const Board *board, const Registry *registry, const Stats *stats,
                     char first[256], char second[256]) {
    int empty = dom_empty_count(board);
    snprintf(first, 256,
             "EVAL score=%" PRId64 " target=%" PRId64 " passed=%d remaining=%d empty=%d chains=%d cleared=%" PRId64,
             board->score, board->target, board->score >= board->target ? 1 : 0,
             board->rows * board->cols - empty, empty, reg_count(registry), board->cleared);
    snprintf(second, 256,
             "STATS count=%d mean=%" PRId64 " median=%" PRId64 " p90=%" PRId64
             " spread=%" PRId64 " outliers=%d best_id=%s best_score=%" PRId64,
             stats->count, stats->mean, stats->median, stats->p90,
             stats->spread, stats->outliers, stats->best_id, stats->best_score);
}

void met_format_state(const Board *board, const Registry *registry,
                      char head[256], char rows[MAX_DIM][256]) {
    int empty = dom_empty_count(board);
    char prev[16];
    if (board->prev_color == 0) {
        snprintf(prev, sizeof(prev), "NONE");
    } else {
        snprintf(prev, sizeof(prev), "%d", board->prev_color);
    }
    snprintf(head, 256,
             "STATE rows=%d cols=%d level=%d colors=%d moves=%" PRId64 " score=%" PRId64
             " target=%" PRId64 " combo=%" PRId64 " cleared=%" PRId64
             " chains=%d empty=%d prev=%s",
             board->rows, board->cols, board->level, board->colors, board->moves,
             board->score, board->target, board->combo, board->cleared,
             reg_count(registry), empty, prev);
    for (int r = 0; r < board->rows; ++r) {
        int used = snprintf(rows[r], 256, "ROW r=%d cells=", r + 1);
        for (int c = 0; c < board->cols; ++c) {
            if (c > 0 && used < 256) used += snprintf(rows[r] + used, (size_t)(256 - used), ",");
            if (used < 256) {
                used += snprintf(rows[r] + used, (size_t)(256 - used), "%d", board->grid[r][c]);
            }
        }
    }
}

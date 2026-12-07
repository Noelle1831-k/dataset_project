#include "common.h"

static void append_text(char *buffer, size_t cap, size_t *used,
                        const char *format, ...) {
    if (*used >= cap - 1) {
        return;
    }
    va_list args;
    va_start(args, format);
    const int written = vsnprintf(buffer + *used, cap - *used, format, args);
    va_end(args);
    if (written < 0) {
        return;
    }
    const size_t amount = (size_t)written;
    if (amount >= cap - *used) {
        *used = cap - 1;
    } else {
        *used += amount;
    }
}

static int ascending_i64(const void *left_raw, const void *right_raw) {
    const int64_t left = *(const int64_t *)left_raw;
    const int64_t right = *(const int64_t *)right_raw;
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

void met_stats(const Player *players, int count, MetStats *stats) {
    memset(stats, 0, sizeof(*stats));
    stats->count = count;
    if (count == 0) {
        return;
    }
    int64_t values[MAX_PLAYERS];
    int64_t total = 0;
    for (int index = 0; index < count; index += 1) {
        values[index] = players[index].best_score;
        total += players[index].best_score;
    }
    qsort(values, (size_t)count, sizeof(int64_t), ascending_i64);
    stats->avg = total / count;
    stats->median = values[(count - 1) / 2];
    stats->p90 = values[(9 * count - 1) / 10];
    const int64_t threshold = stats->avg > 0 ? stats->avg * 2 : 0;
    for (int index = 0; index < count; index += 1) {
        if (values[index] > threshold) {
            stats->outliers += 1;
        }
    }
}

void met_render_filter(const Player *players, int count, char *buffer,
                       size_t cap) {
    MetStats stats;
    met_stats(players, count, &stats);
    size_t used = 0;
    append_text(buffer, cap, &used, "COUNT %" PRId64 "\n", stats.count);
    append_text(buffer, cap, &used, "AVG %" PRId64 "\n", stats.avg);
    append_text(buffer, cap, &used, "MEDIAN %" PRId64 "\n", stats.median);
    append_text(buffer, cap, &used, "P90 %" PRId64 "\n", stats.p90);
    append_text(buffer, cap, &used, "OUTLIERS %" PRId64, stats.outliers);
    for (int index = 0; index < count; index += 1) {
        const Player *player = &players[index];
        append_text(buffer, cap, &used,
                    "\nROW name=%s theme=%s difficulty=%s best=%" PRId64
                    " games=%" PRId64,
                    player->name, player->theme, player->difficulty,
                    player->best_score, player->games);
    }
}

void met_render_leaderboard(const Player *players, int count, char *buffer,
                            size_t cap) {
    size_t used = 0;
    append_text(buffer, cap, &used, "TOP %d", count);
    for (int index = 0; index < count; index += 1) {
        const Player *player = &players[index];
        append_text(buffer, cap, &used,
                    "\nRANK %d name=%s score=%" PRId64 " games=%" PRId64,
                    index + 1, player->name, player->best_score, player->games);
    }
}

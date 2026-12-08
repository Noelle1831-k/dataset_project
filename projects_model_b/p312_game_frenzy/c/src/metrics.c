#include "common.h"

static int compare_i64(const void *left_ptr, const void *right_ptr) {
    int64_t left = *(const int64_t *)left_ptr;
    int64_t right = *(const int64_t *)right_ptr;
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

static int64_t nearest_rank(int64_t *values, int count, int numerator,
                            int denominator) {
    if (count == 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(int64_t), compare_i64);
    int64_t rank = ((int64_t)count * numerator + denominator - 1)
        / denominator;
    if (rank < 1) {
        rank = 1;
    }
    return values[rank - 1];
}

MetricSet met_evaluate(const Player *players, int count) {
    MetricSet metrics = {0, 0, 0, 0};
    if (count == 0) {
        return metrics;
    }
    int64_t total = 0;
    int64_t top = 0;
    int64_t *scores = (int64_t *)malloc(sizeof(int64_t) * (size_t)count);
    if (scores == NULL) {
        return metrics;
    }
    for (int index = 0; index < count; ++index) {
        total += players[index].score;
        scores[index] = players[index].score;
        if (players[index].score > top) {
            top = players[index].score;
        }
    }
    metrics.mean_score = total / count;
    qsort(scores, (size_t)count, sizeof(int64_t), compare_i64);
    int middle = count / 2;
    if (count % 2 == 1) {
        metrics.median_score = scores[middle];
    } else {
        metrics.median_score = (scores[middle - 1] + scores[middle]) / 2;
    }
    metrics.p90_score = nearest_rank(scores, count, 9, 10);
    metrics.top_score = top;
    free(scores);
    return metrics;
}

void met_render_player(const Player *player, char *output, size_t capacity) {
    snprintf(output, capacity,
             "REPORT id=%s role=%s hp=%" PRId64 " max=%" PRId64
             " atk=%" PRId64 " def=%" PRId64 " item=%s score=%" PRId64
             " wins=%" PRId64 " losses=%" PRId64 " kos=%" PRId64,
             player->pid, player->role, player->hp, player->max_hp,
             player->atk, player->defense, player->item, player->score,
             player->wins, player->losses, player->kos);
}

void met_render_row(int index, const Player *player, char *output,
                    size_t capacity) {
    snprintf(output, capacity,
             "ROW pos=%d id=%s role=%s hp=%" PRId64 " score=%" PRId64
             " kos=%" PRId64 " item=%s", index, player->pid, player->role,
             player->hp, player->score, player->kos, player->item);
}

void met_render_rank(int index, const Player *player, char *output,
                     size_t capacity) {
    snprintf(output, capacity,
             "RANK rank=%d id=%s score=%" PRId64 " kos=%" PRId64
             " wins=%" PRId64 " losses=%" PRId64, index, player->pid,
             player->score, player->kos, player->wins, player->losses);
}

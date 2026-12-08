#include "common.h"

static int met_int_cmp(const void *left, const void *right)
{
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

int64_t met_mean(const int64_t *values, int count)
{
    int64_t total = 0;
    int index;
    if (count <= 0) {
        return 0;
    }
    for (index = 0; index < count; ++index) {
        total += values[index];
    }
    return total / count;
}

int64_t met_median(const int64_t *values, int count)
{
    int64_t ordered[MAX_PLAYERS];
    int middle;
    if (count <= 0) {
        return 0;
    }
    memcpy(ordered, values, sizeof(int64_t) * (size_t)count);
    qsort(ordered, (size_t)count, sizeof(int64_t), met_int_cmp);
    middle = count / 2;
    if (count % 2 == 1) {
        return ordered[middle];
    }
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

int64_t met_p90(const int64_t *values, int count)
{
    int64_t ordered[MAX_PLAYERS];
    int64_t index;
    if (count <= 0) {
        return 0;
    }
    memcpy(ordered, values, sizeof(int64_t) * (size_t)count);
    qsort(ordered, (size_t)count, sizeof(int64_t), met_int_cmp);
    index = (90 * (int64_t)count + 99) / 100 - 1;
    if (index < 0) {
        index = 0;
    }
    return ordered[(int)index];
}

Summary met_summarize(PlayerPtr *players, int count)
{
    Summary summary;
    int64_t scores[MAX_PLAYERS];
    int index;
    memset(&summary, 0, sizeof(summary));
    summary.count = count;
    for (index = 0; index < count; ++index) {
        const Player *player = players[index];
        summary.goals += player->goals;
        summary.assists += player->assists;
        summary.saves += player->saves;
        scores[index] = dom_score(player);
    }
    summary.mean_score = met_mean(scores, count);
    summary.median_score = met_median(scores, count);
    summary.p90_score = met_p90(scores, count);
    for (index = 0; index < count; ++index) {
        if (summary.mean_score > 0 && scores[index] > summary.mean_score * 2) {
            summary.outliers += 1;
        }
    }
    return summary;
}

void met_format_player(const Player *player, char *buffer, size_t capacity)
{
    snprintf(buffer, capacity,
             "PLAYER id=%s name=%s sport=%s role=%s goals=%" PRId64
             " assists=%" PRId64 " saves=%" PRId64 " score=%" PRId64,
             player->pid, player->name, player->sport, player->role,
             player->goals, player->assists, player->saves, dom_score(player));
}

void met_format_rank(int rank, const Player *player, const char *metric,
                     char *buffer, size_t capacity)
{
    snprintf(buffer, capacity, "RANK n=%d id=%s name=%s value=%" PRId64,
             rank, player->pid, player->name, dom_metric(player, metric));
}

void met_format_summary(const Summary *summary, char *buffer, size_t capacity)
{
    snprintf(buffer, capacity,
             "SUMMARY count=%" PRId64 " goals=%" PRId64 " assists=%" PRId64
             " saves=%" PRId64 " mean_score=%" PRId64 " median_score=%" PRId64
             " p90_score=%" PRId64 " outliers=%" PRId64,
             summary->count, summary->goals, summary->assists, summary->saves,
             summary->mean_score, summary->median_score, summary->p90_score,
             summary->outliers);
}

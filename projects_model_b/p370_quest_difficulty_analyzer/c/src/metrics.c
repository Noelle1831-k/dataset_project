#include "common.h"

static int order_int(const void *left, const void *right)
{
    int a = *(const int *)left;
    int b = *(const int *)right;
    return (a > b) - (a < b);
}

static void collect_scores(const Quest *quests, int count, int *scores)
{
    for (int i = 0; i < count; ++i) {
        scores[i] = dom_score(&quests[i]);
    }
    qsort(scores, (size_t)count, sizeof(int), order_int);
}

int64_t met_mean(const Quest *quests, int count)
{
    if (count <= 0) {
        return 0;
    }
    int64_t total = 0;
    for (int i = 0; i < count; ++i) {
        total += dom_score(&quests[i]);
    }
    return total / count;
}

int64_t met_median(const Quest *quests, int count)
{
    if (count <= 0) {
        return 0;
    }
    int scores[MAX_QUESTS];
    collect_scores(quests, count, scores);
    int middle = count / 2;
    if (count % 2 == 1) {
        return scores[middle];
    }
    return (scores[middle - 1] + scores[middle]) / 2;
}

int64_t met_percentile(const Quest *quests, int count, int pct)
{
    if (count <= 0) {
        return 0;
    }
    int scores[MAX_QUESTS];
    collect_scores(quests, count, scores);
    int index = (count * pct + 99) / 100 - 1;
    if (index < 0) {
        index = 0;
    }
    if (index >= count) {
        index = count - 1;
    }
    return scores[index];
}

void met_render_quests(const Quest *quests, int count, const char *label)
{
    printf("%s count=%d\n", label, count);
    char line[256];
    for (int i = 0; i < count; ++i) {
        dom_line(&quests[i], line, sizeof(line));
        printf("%s\n", line);
    }
}

StatusCode met_render_leaderboard(const Quest *quests, int count)
{
    if (count <= 0) {
        return ST_EMPTY;
    }
    int64_t mean = met_mean(quests, count);
    int64_t median = met_median(quests, count);
    int64_t p90 = met_percentile(quests, count, 90);
    printf("LEADERBOARD count=%d mean=%" PRId64 " median=%" PRId64 " p90=%" PRId64 "\n",
           count, mean, median, p90);
    for (int i = 0; i < count; ++i) {
        printf("RANK %d id=%s score=%d band=%s\n", i + 1, quests[i].id,
               dom_score(&quests[i]), dom_band(&quests[i]));
    }
    return ST_OK;
}

int met_band_count(const Quest *quests, int count, const char *band)
{
    int total = 0;
    for (int i = 0; i < count; ++i) {
        if (strcmp(dom_band(&quests[i]), band) == 0) {
            total += 1;
        }
    }
    return total;
}

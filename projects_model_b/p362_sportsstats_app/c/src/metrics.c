#include "common.h"

static int compare_i64(const void *left, const void *right) {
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

static int64_t percentile(int64_t *values, int count, int percent) {
    if (count == 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(int64_t), compare_i64);
    int index = (count - 1) * percent / 100;
    return values[index];
}

int met_summarize(const PlayerList *list, Summary *summary) {
    memset(summary, 0, sizeof(Summary));
    summary->count = list->count;
    if (list->count == 0) {
        return 0;
    }
    int64_t total = 0;
    int64_t points[REG_MAX];
    int64_t impacts[REG_MAX];
    for (int index = 0; index < list->count; index++) {
        const Player *player = list->items[index];
        total += dom_impact(player);
        points[index] = player->points;
        impacts[index] = dom_impact(player);
        if (summary->leader == NULL || dom_impact(player) > dom_impact(summary->leader) ||
            (dom_impact(player) == dom_impact(summary->leader) &&
             strcmp(player->id, summary->leader->id) < 0)) {
            summary->leader = player;
        }
    }
    summary->mean_impact = total / summary->count;
    summary->median_points = percentile(points, list->count, 50);
    summary->p90_impact = percentile(impacts, list->count, 90);
    return 1;
}

void met_print_player(const Player *player) {
    printf("PLAYER id=%s name=%s sport=%s team=%s rating=%" PRId64
           " games=%" PRId64 " wins=%" PRId64 " draws=%" PRId64
           " points=%" PRId64 " assists=%" PRId64 " minutes=%" PRId64
           " impact=%" PRId64 " efficiency=%" PRId64 "\n",
           player->id, player->name, player->sport, player->team, player->rating,
           player->games, player->wins, player->draws, player->points,
           player->assists, player->minutes, dom_impact(player),
           dom_efficiency(player));
}

void met_print_ranking(const PlayerList *list, const char *metric) {
    for (int index = 0; index < list->count; index++) {
        const Player *player = list->items[index];
        printf("rank=%d id=%s name=%s team=%s value=%" PRId64 "\n",
               index + 1, player->id, player->name, player->team,
               dom_metric(player, metric));
    }
}

void met_print_summary(const Summary *summary) {
    printf("SUMMARY count=%" PRId64 "\n", summary->count);
    printf("MEAN_IMPACT value=%" PRId64 "\n", summary->mean_impact);
    printf("MEDIAN_POINTS value=%" PRId64 "\n", summary->median_points);
    printf("P90_IMPACT value=%" PRId64 "\n", summary->p90_impact);
    printf("TOP id=%s value=%" PRId64 "\n", summary->leader->id,
           dom_impact(summary->leader));
    printf("END\n");
}

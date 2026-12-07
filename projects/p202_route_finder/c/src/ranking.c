#include "app.h"

int road_score(const Road *road) {
    return road->quality * 100 + (10 - road->traffic) * 50;
}

static int compare_candidates(const void *left, const void *right) {
    const Road *a = (const Road *)left;
    const Road *b = (const Road *)right;
    int score_a = road_score(a);
    int score_b = road_score(b);
    if (score_a != score_b) {
        return score_a > score_b ? -1 : 1;
    }
    if (a->distance != b->distance) {
        return a->distance < b->distance ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

int rank_roads(const Store *store, int limit, int min_quality, int max_traffic,
    RankRow *rows) {
    Road candidates[MAX_ROADS];
    int amount = 0;
    int index;
    int output = 0;
    for (index = 0; index < store->count; index += 1) {
        if (matches_filters(&store->roads[index], min_quality, max_traffic)) {
            candidates[amount] = store->roads[index];
            amount += 1;
        }
    }
    if (amount == 0) {
        return 0;
    }
    qsort(candidates, amount, sizeof(Road), compare_candidates);
    for (index = 0; index < amount && index < limit; index += 1) {
        rows[output].position = output + 1;
        rows[output].road = candidates[index];
        rows[output].road_score = road_score(&candidates[index]);
        output += 1;
    }
    return output;
}

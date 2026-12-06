#include "app.h"

#include <stdio.h>
#include <string.h>

static int rank_compare(const PlayerAgg *left, const PlayerAgg *right, int metric) {
    if (metric == 0) {
        if (left->acc_bp != right->acc_bp) {
            return left->acc_bp > right->acc_bp ? -1 : 1;
        }
        if (left->attempts != right->attempts) {
            return left->attempts > right->attempts ? -1 : 1;
        }
    } else if (metric == 1) {
        if (left->points != right->points) {
            return left->points > right->points ? -1 : 1;
        }
        if (left->acc_bp != right->acc_bp) {
            return left->acc_bp > right->acc_bp ? -1 : 1;
        }
        if (left->attempts != right->attempts) {
            return left->attempts > right->attempts ? -1 : 1;
        }
    } else {
        if (left->attempts != right->attempts) {
            return left->attempts > right->attempts ? -1 : 1;
        }
        if (left->points != right->points) {
            return left->points > right->points ? -1 : 1;
        }
    }
    return strcmp(left->player, right->player);
}

int ranking_print(Store *store, int metric, int top_n) {
    PlayerAgg players[APP_MAX_PLAYERS];
    int count = analytics_collect(store, players, APP_MAX_PLAYERS);
    PlayerAgg eligible[APP_MAX_PLAYERS];
    int eligible_count = 0;
    int index = 0;
    while (index < count) {
        if (players[index].attempts >= 3) {
            eligible[eligible_count] = players[index];
            eligible_count += 1;
        }
        index += 1;
    }
    index = 1;
    while (index < eligible_count) {
        PlayerAgg key = eligible[index];
        int position = index - 1;
        while (position >= 0 && rank_compare(&eligible[position], &key, metric) > 0) {
            eligible[position + 1] = eligible[position];
            position -= 1;
        }
        eligible[position + 1] = key;
        index += 1;
    }
    int shown = eligible_count < top_n ? eligible_count : top_n;
    index = 0;
    while (index < shown) {
        printf("RANK %d %s %d %d %d\n", index + 1, eligible[index].player,
               eligible[index].acc_bp, eligible[index].points, eligible[index].attempts);
        index += 1;
    }
    printf("RANK_END %d\n", shown);
    return shown;
}

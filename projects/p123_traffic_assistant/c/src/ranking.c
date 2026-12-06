#include "app.h"

long long congestion_score(const Road *road) {
    return road->flow * 2 + road->accident * 500 + (10000 - road->quality);
}

static int compare_ranked(const void *left, const void *right) {
    const Road *road_left = *(Road * const *)left;
    const Road *road_right = *(Road * const *)right;
    long long score_left = congestion_score(road_left);
    long long score_right = congestion_score(road_right);
    if (score_left != score_right) {
        return score_left > score_right ? -1 : 1;
    }
    return strcmp(road_left->id, road_right->id);
}

void command_top(State *state, int argc, char **args, Output *out) {
    Road *rows[MAX_ROADS];
    long long limit = 0;
    int count;
    int index;
    if (!exact_args(argc, 1)) {
        output_add(out, "ERR ARGS");
        return;
    }
    if (!parse_integer(args[0], &limit)) {
        output_add(out, "ERR NUM");
        return;
    }
    if (limit < 1 || limit > 50) {
        output_add(out, "ERR RANGE");
        return;
    }
    count = road_collect(state, rows);
    qsort(rows, (size_t)count, sizeof(Road *), compare_ranked);
    for (index = 0; index < count && index < limit; index += 1) {
        output_format(out, "RANK %d %s %lld", index + 1, rows[index]->id,
                      congestion_score(rows[index]));
    }
    output_add(out, "END");
}

#include "app.h"

static int compare_int(const void *left, const void *right) {
    int first = *(const int *)left;
    int second = *(const int *)right;
    if (first < second) {
        return -1;
    } else if (first > second) {
        return 1;
    }
    return 0;
}

int average_skill(const Store *store) {
    if (store->count == 0) {
        return 0;
    }
    int total = 0;
    for (int index = 0; index < store->count; ++index) {
        total += store->players[index].skill;
    }
    return total / store->count;
}

int median_skill(const Store *store) {
    if (store->count == 0) {
        return 0;
    }
    int *values = (int *)malloc(sizeof(int) * (size_t)store->count);
    if (values == NULL) {
        return 0;
    }
    for (int index = 0; index < store->count; ++index) {
        values[index] = store->players[index].skill;
    }
    qsort(values, (size_t)store->count, sizeof(int), compare_int);
    int middle = store->count / 2;
    int result = 0;
    if (store->count % 2 == 1) {
        result = values[middle];
    } else {
        result = (values[middle - 1] + values[middle]) / 2;
    }
    free(values);
    return result;
}

int average_actual(const Store *store) {
    int games = total_games(store);
    if (games == 0) {
        return 0;
    }
    return total_actual(store) / games;
}

int outlier_player(const Store *store) {
    int best_pid = 0;
    int best_gap = -1;
    for (int index = 0; index < store->count; ++index) {
        const Player *player = &store->players[index];
        int gap = abs(bias_of(player));
        if (gap > best_gap) {
            best_gap = gap;
            best_pid = player->pid;
        } else if (gap == best_gap && player->pid < best_pid) {
            best_pid = player->pid;
        }
    }
    return best_pid;
}

int predicted_total(const Store *store, const char *gtype) {
    int total = 0;
    for (int index = 0; index < store->count; ++index) {
        total += predict_score(&store->players[index], gtype, store->count);
    }
    return total;
}

void print_stats(const Store *store) {
    printf("STATS players=%d games=%d avg_skill=%d median_skill=%d avg_actual=%d best=%d outlier=%d\n",
           store->count, total_games(store), average_skill(store),
           median_skill(store), average_actual(store),
           best_player(store, "ARENA"), outlier_player(store));
}

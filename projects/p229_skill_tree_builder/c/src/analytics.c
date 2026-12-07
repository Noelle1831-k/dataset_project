#include "app.h"

static int compare_ints(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

int analytics_median(const Store *state) {
    int powers[MAX_NODES];
    int count = 0;
    int index;
    for (index = 0; index < state->node_count; index++) {
        if (state->nodes[index].learned) {
            powers[count] = state->nodes[index].power;
            count++;
        }
    }
    if (count == 0) {
        return 0;
    }
    qsort(powers, (size_t)count, sizeof(int), compare_ints);
    if (count % 2 == 1) {
        return powers[count / 2];
    }
    return (powers[count / 2 - 1] + powers[count / 2]) / 2;
}

int analytics_average(const Store *state) {
    int learned = store_learned_count(state);
    long long total = 0;
    int index;
    if (learned == 0) {
        return 0;
    }
    for (index = 0; index < state->node_count; index++) {
        if (state->nodes[index].learned) {
            total += state->nodes[index].power;
        }
    }
    return (int)(total / learned);
}

long long analytics_score(const Store *state) {
    long long power = 0;
    int used = store_used_points(state);
    int index;
    for (index = 0; index < state->node_count; index++) {
        if (state->nodes[index].learned) {
            power += state->nodes[index].power;
        }
    }
    if (used <= 0) {
        return 0;
    }
    return (power * 100) / used;
}

void analytics_report(const Store *state, char *buffer, size_t capacity) {
    long long power = 0;
    int index;
    int used = store_used_points(state);
    int remaining = state->total - used;
    for (index = 0; index < state->node_count; index++) {
        if (state->nodes[index].learned) {
            power += state->nodes[index].power;
        }
    }
    snprintf(buffer, capacity,
             "STATS nodes=%d learned=%d remaining=%d used=%d power=%lld "
             "avg=%d median=%d score=%lld",
             store_node_count(state), store_learned_count(state), remaining,
             used, power, analytics_average(state), analytics_median(state),
             analytics_score(state));
}

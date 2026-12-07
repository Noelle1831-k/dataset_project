#include "app.h"

static int total_heat(const District *nodes, int n) {
    int total = 0;
    for (int i = 0; i < n; i += 1) {
        total += nodes[i].heat;
    }
    return total;
}

static int total_crimes(const District *nodes, int n) {
    int total = 0;
    for (int i = 0; i < n; i += 1) {
        total += nodes[i].crimes;
    }
    return total;
}

static int total_crew(const District *nodes, int n) {
    int count = 0;
    for (int i = 0; i < n; i += 1) {
        count += nodes[i].crew;
    }
    return count;
}

static int mean_of(int total, int count) {
    if (count <= 0) {
        return 0;
    }
    return total / count;
}

static int median_heat(const District *nodes, int n) {
    if (n <= 0) {
        return 0;
    }
    int values[MAX_DISTRICTS];
    for (int i = 0; i < n; i += 1) {
        values[i] = nodes[i].heat;
    }
    int i = 1;
    while (i < n) {
        int cur = values[i];
        int j = i - 1;
        while (j >= 0 && values[j] > cur) {
            values[j + 1] = values[j];
            j -= 1;
        }
        values[j + 1] = cur;
        i += 1;
    }
    int mid = n / 2;
    if (n % 2 == 1) {
        return values[mid];
    }
    return (values[mid - 1] + values[mid]) / 2;
}

static int max_level(const District *nodes, int n) {
    int best = 0;
    for (int i = 0; i < n; i += 1) {
        if (nodes[i].level > best) {
            best = nodes[i].level;
        }
    }
    return best;
}

void print_stats(const World *world) {
    District nodes[MAX_DISTRICTS];
    int n = world_ordered(world, nodes, MAX_DISTRICTS);
    int heat = total_heat(nodes, n);
    int crimes = total_crimes(nodes, n);
    int crew = total_crew(nodes, n);
    printf("STATS %d %d %d %d %d %d %d\n", n, heat, crimes, crew,
           mean_of(heat, n), median_heat(nodes, n), max_level(nodes, n));
}

void print_state(const World *world, const History *hist) {
    printf("STATE %d %d %d %d %d\n", world_size(world), world->capacity,
           world->heat_limit, history_depth(hist), world->tick);
}

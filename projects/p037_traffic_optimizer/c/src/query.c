#include "app.h"

static int row_less(const struct Store *store, int left, int right) {
    const struct Road *a = &store->roads[left];
    const struct Road *b = &store->roads[right];
    if (a->congestion != b->congestion) {
        return a->congestion < b->congestion;
    }
    if (a->accidents != b->accidents) {
        return a->accidents < b->accidents;
    }
    if (a->distance != b->distance) {
        return a->distance < b->distance;
    }
    return a->road_id < b->road_id;
}

void cmd_list(struct Store *store, char **args, int argc, char *out, size_t cap) {
    if (!argument_count(argc, 2)) {
        set_output(out, cap, "ERR ARGS");
        return;
    }
    long long values[2];
    if (!parse_ints(args, argc, values)) {
        set_output(out, cap, "ERR ARGS");
        return;
    }
    if (!in_range(values[0], 1, MAX_NODE)) {
        set_output(out, cap, "ERR RANGE");
        return;
    }
    if (!in_range(values[1], 0, 10)) {
        set_output(out, cap, "ERR RANGE");
        return;
    }
    int node = (int)values[0];
    int max_congestion = (int)values[1];
    int matches[MAX_ROADS];
    int count = 0;
    int i = 0;
    while (i < store->count) {
        if (store->roads[i].active && store->roads[i].src == node &&
            store->roads[i].congestion <= max_congestion) {
            matches[count] = i;
            count += 1;
        }
        i += 1;
    }
    i = 1;
    while (i < count) {
        int key = matches[i];
        int j = i - 1;
        while (j >= 0 && row_less(store, key, matches[j])) {
            matches[j + 1] = matches[j];
            j -= 1;
        }
        matches[j + 1] = key;
        i += 1;
    }
    append_output(out, cap, "LIST %d", count);
    i = 0;
    while (i < count) {
        const struct Road *road = &store->roads[matches[i]];
        append_output(out, cap, "\nROAD %d %d %d %d %d %d", road->road_id, road->dst,
                      road->distance, road->speed, road->congestion, road->accidents);
        i += 1;
    }
}

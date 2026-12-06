#include "app.h"

int ranking_metric(const Store *store, const char *stop_id, int metric) {
    if (metric == METRIC_OUT) {
        return store_out_degree(store, stop_id);
    }
    if (metric == METRIC_IN) {
        return store_in_degree(store, stop_id);
    }
    int start = store_find_stop(store, stop_id);
    if (start < 0) {
        return 0;
    }
    bool visited[MAX_STOPS];
    int stack[MAX_STOPS];
    for (int index = 0; index < MAX_STOPS; index += 1) {
        visited[index] = false;
    }
    visited[start] = true;
    int top = 0;
    stack[top] = start;
    top += 1;
    int count = 0;
    while (top > 0) {
        top -= 1;
        int node = stack[top];
        for (int index = 0; index < store->route_count; index += 1) {
            const Route *route = &store->routes[index];
            if (strcmp(route->from, store->stops[node].id) != 0) {
                continue;
            }
            int next = store_find_stop(store, route->to);
            if (next < 0 || visited[next]) {
                continue;
            }
            visited[next] = true;
            count += 1;
            stack[top] = next;
            top += 1;
        }
    }
    return count;
}

int ranking_top_stops(const Store *store, int k, int metric, char ids[][ID_LEN],
               int *values, int capacity) {
    int count = store->stop_count;
    if (count > capacity) {
        count = capacity;
    }
    for (int index = 0; index < count; index += 1) {
        copy_id(ids[index], store->stops[index].id);
        values[index] = ranking_metric(store, store->stops[index].id, metric);
    }
    for (int index = 1; index < count; index += 1) {
        char key_id[ID_LEN];
        copy_id(key_id, ids[index]);
        int key_value = values[index];
        int cursor = index - 1;
        while (cursor >= 0) {
            bool lower = values[cursor] < key_value;
            bool tie_after = values[cursor] == key_value && strcmp(ids[cursor], key_id) > 0;
            if (!lower && !tie_after) {
                break;
            }
            copy_id(ids[cursor + 1], ids[cursor]);
            values[cursor + 1] = values[cursor];
            cursor -= 1;
        }
        copy_id(ids[cursor + 1], key_id);
        values[cursor + 1] = key_value;
    }
    return k < count ? k : count;
}

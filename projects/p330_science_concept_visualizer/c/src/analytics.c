#include "app.h"

#define OUT_MAX 4096

static int median_of(int *values, int count) {
    if (count == 0) {
        return 0;
    }
    for (int i = 1; i < count; i++) {
        int key = values[i];
        int j = i - 1;
        while (j >= 0 && values[j] > key) {
            values[j + 1] = values[j];
            j--;
        }
        values[j + 1] = key;
    }
    int mid = count / 2;
    if (count % 2 == 1) {
        return values[mid];
    }
    return (values[mid - 1] + values[mid]) / 2;
}

char *stats_scenes(Store *store, char args[][TOKEN_MAX], int argc) {
    static char out[OUT_MAX];
    if (argc != 1) {
        return "ERR BAD_ARGS";
    }
    char domain[8];
    const char *domain_ptr = NULL;
    if (strcmp(args[0], "*") != 0) {
        if (!normalize_domain(args[0], domain)) {
            return "ERR BAD_DOMAIN";
        }
        domain_ptr = domain;
    }
    int ids[MAX_SCENES];
    bool selected[MAX_SCENES];
    for (int i = 0; i < MAX_SCENES; i++) {
        selected[i] = false;
    }
    int total = store_collect_ids(store, ids);
    int count = 0;
    int durations[MAX_SCENES];
    int complexities[MAX_SCENES];
    long long total_duration = 0;
    long long total_layers = 0;
    for (int i = 0; i < total; i++) {
        const Scene *scene = &store->scenes[ids[i]];
        if (domain_ptr != NULL &&
            strcmp(scene->domain, domain_ptr) != 0) {
            continue;
        }
        selected[ids[i]] = true;
        durations[count] = scene->duration;
        complexities[count] = scene->complexity;
        total_duration += scene->duration;
        total_layers += scene->layers;
        count++;
    }
    long long average = 0;
    int median = 0;
    int max_complexity = 0;
    if (count > 0) {
        average = total_duration / count;
        median = median_of(durations, count);
        for (int i = 0; i < count; i++) {
            if (complexities[i] > max_complexity) {
                max_complexity = complexities[i];
            }
        }
    }
    int link_count = 0;
    for (int i = 0; i < store->edge_count; i++) {
        int first = store_find(store, store->edges[i].a);
        int second = store_find(store, store->edges[i].b);
        if (first < 0 || second < 0) {
            continue;
        }
        if (selected[first] && selected[second]) {
            link_count++;
        }
    }
    snprintf(out, OUT_MAX, "OK STATS %d %lld %lld %d %d %lld %d",
             count, total_duration, average, median,
             max_complexity, total_layers, link_count);
    return out;
}

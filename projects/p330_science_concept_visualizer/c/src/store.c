#include "app.h"

void store_init(Store *store) {
    store->scene_count = 0;
    store->edge_count = 0;
}

int store_find(const Store *store, const char *sid) {
    for (int i = 0; i < store->scene_count; i++) {
        if (strcmp(store->scenes[i].sid, sid) == 0) {
            return i;
        }
    }
    return -1;
}

bool store_has(const Store *store, const char *sid) {
    return store_find(store, sid) >= 0;
}

bool store_put(Store *store, const Scene *scene) {
    if (store->scene_count >= MAX_SCENES) {
        return false;
    }
    store->scenes[store->scene_count] = *scene;
    store->scene_count++;
    return true;
}

bool store_remove(Store *store, const char *sid) {
    int found = store_find(store, sid);
    if (found < 0) {
        return false;
    }
    for (int i = found; i + 1 < store->scene_count; i++) {
        store->scenes[i] = store->scenes[i + 1];
    }
    store->scene_count--;
    int keep = 0;
    for (int i = 0; i < store->edge_count; i++) {
        Edge edge = store->edges[i];
        if (strcmp(edge.a, sid) != 0 && strcmp(edge.b, sid) != 0) {
            store->edges[keep] = edge;
            keep++;
        }
    }
    store->edge_count = keep;
    return true;
}

int store_edge_weight(const Store *store, const char *a, const char *b) {
    for (int i = 0; i < store->edge_count; i++) {
        if (strcmp(store->edges[i].a, a) == 0 &&
            strcmp(store->edges[i].b, b) == 0) {
            return store->edges[i].weight;
        }
    }
    return -1;
}

void store_set_edge(Store *store, const char *a, const char *b, int weight) {
    for (int i = 0; i < store->edge_count; i++) {
        if (strcmp(store->edges[i].a, a) == 0 &&
            strcmp(store->edges[i].b, b) == 0) {
            store->edges[i].weight = weight;
            return;
        }
    }
    if (store->edge_count >= MAX_EDGES) {
        return;
    }
    strcpy(store->edges[store->edge_count].a, a);
    strcpy(store->edges[store->edge_count].b, b);
    store->edges[store->edge_count].weight = weight;
    store->edge_count++;
}

int store_degree(const Store *store, const char *sid) {
    int total = 0;
    for (int i = 0; i < store->edge_count; i++) {
        if (strcmp(store->edges[i].a, sid) == 0) {
            total += store->edges[i].weight;
        } else if (strcmp(store->edges[i].b, sid) == 0) {
            total += store->edges[i].weight;
        }
    }
    return total;
}

int store_collect_ids(const Store *store, int *idx) {
    int n = store->scene_count;
    for (int i = 0; i < n; i++) {
        idx[i] = i;
    }
    for (int i = 1; i < n; i++) {
        int key = idx[i];
        int j = i - 1;
        while (j >= 0 &&
               strcmp(store->scenes[idx[j]].sid,
                      store->scenes[key].sid) > 0) {
            idx[j + 1] = idx[j];
            j--;
        }
        idx[j + 1] = key;
    }
    return n;
}

void store_restore(Store *store, const Snapshot *snap) {
    *store = *snap;
}

void history_init(History *hist) {
    hist->slots = (Snapshot *)calloc(HISTORY_CAP, sizeof(Snapshot));
    hist->count = 0;
}

void history_free(History *hist) {
    free(hist->slots);
    hist->slots = NULL;
    hist->count = 0;
}

void history_record(History *hist, const Store *store) {
    if (hist->count >= HISTORY_CAP) {
        for (int i = 0; i + 1 < hist->count; i++) {
            hist->slots[i] = hist->slots[i + 1];
        }
        hist->count = HISTORY_CAP - 1;
    }
    hist->slots[hist->count] = *store;
    hist->count++;
}

int history_depth(const History *hist) {
    return hist->count;
}

int history_undo(History *hist, Store *store, int steps) {
    int applied = 0;
    while (applied < steps && hist->count > 0) {
        hist->count--;
        store_restore(store, &hist->slots[hist->count]);
        applied++;
    }
    return applied;
}

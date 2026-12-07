#include "app.h"

const char *score_status(int score) {
    if (score < 2500) {
        return "FREE";
    }
    if (score < 5000) {
        return "MODERATE";
    }
    if (score < 7500) {
        return "HEAVY";
    }
    return "SEVERE";
}

int compute_score(int lanes, int volume, int occupancy, int incidents) {
    int capacity = lanes * 1800;
    int flow = (volume * 10000) / capacity;
    if (flow > 10000) {
        flow = 10000;
    }
    int base = (2 * flow + 3 * occupancy) / 5;
    int score = base + incidents * 500;
    if (score > 10000) {
        score = 10000;
    }
    return score;
}

int compute_delay(int length_m, int speed_kmh, int score) {
    long long numerator = (long long)length_m * 36 * score;
    long long denominator = (long long)speed_kmh * 100000;
    return (int)(numerator / denominator);
}

void segment_init(Segment *segment, const char *id, const char *name,
                  int lanes, int length, int speed) {
    memset(segment, 0, sizeof(Segment));
    snprintf(segment->id, ID_LEN, "%s", id);
    snprintf(segment->name, NAME_LEN, "%s", name);
    segment->lanes = lanes;
    segment->length = length;
    segment->speed = speed;
    segment->volume = 0;
    segment->occupancy = 0;
    segment->incidents = 0;
    segment->score = 0;
    snprintf(segment->status, sizeof(segment->status), "%s", "FREE");
    segment->delay = 0;
}

void segment_refresh(Segment *segment) {
    segment->score = compute_score(segment->lanes, segment->volume,
                                   segment->occupancy, segment->incidents);
    snprintf(segment->status, sizeof(segment->status), "%s",
             score_status(segment->score));
    segment->delay = compute_delay(segment->length, segment->speed,
                                   segment->score);
}

void store_init(Store *store) {
    store->count = 0;
}

int store_count(const Store *store) {
    return store->count;
}

Segment *store_find(Store *store, const char *id) {
    for (int i = 0; i < store->count; i += 1) {
        if (strcmp(store->items[i].id, id) == 0) {
            return &store->items[i];
        }
    }
    return NULL;
}

Segment *store_add(Store *store, const Segment *segment) {
    if (store->count >= MAX_SEGMENTS) {
        return NULL;
    }
    int index = store->count;
    store->items[index] = *segment;
    store->count += 1;
    return &store->items[index];
}

int store_remove(Store *store, const char *id) {
    for (int i = 0; i < store->count; i += 1) {
        if (strcmp(store->items[i].id, id) == 0) {
            for (int j = i; j + 1 < store->count; j += 1) {
                store->items[j] = store->items[j + 1];
            }
            store->count -= 1;
            return 1;
        }
    }
    return 0;
}

#include "app.h"

long long query_squared_distance(const int *left, const int *right, int count) {
    long long total = 0;
    for (int i = 0; i < count; i += 1) {
        long long diff = (long long)left[i] - (long long)right[i];
        total += diff * diff;
    }
    return total;
}

void query_build_neighbors(const Dataset *dataset, const int *features,
                           const char *exclude_id, NeighborList *out) {
    SampleList rows;
    store_sample_list(dataset, &rows);
    out->count = 0;
    for (int i = 0; i < rows.count; i += 1) {
        const Sample *sample = rows.items[i];
        if (exclude_id != NULL && strcmp(sample->id, exclude_id) == 0) {
            continue;
        }
        Neighbor *neighbor = &out->items[out->count];
        neighbor->distance = query_squared_distance(features, sample->features,
                                                    dataset->feature_count);
        size_t length = strlen(sample->id);
        memcpy(neighbor->sample_id, sample->id, length + 1);
        neighbor->label = sample->label;
        out->count += 1;
    }
}

void query_select(const Dataset *dataset, const int *features, const char *exclude_id,
                  NeighborList *out) {
    query_build_neighbors(dataset, features, exclude_id, out);
    rank_nearest(out, dataset->model_k);
}

VoteResult query_vote(const NeighborList *selected) {
    VoteResult result;
    result.valid = selected->count > 0;
    result.label = -1;
    result.confidence = 0;
    result.mean_distance = 0;
    if (!result.valid) {
        return result;
    }
    int counts[MAX_CLASSES] = {0};
    long long sums[MAX_CLASSES] = {0};
    for (int i = 0; i < selected->count; i += 1) {
        int label = selected->items[i].label;
        counts[label] += 1;
        sums[label] += selected->items[i].distance;
    }
    int best = -1;
    for (int label = 0; label < MAX_CLASSES; label += 1) {
        if (counts[label] > best) {
            best = counts[label];
            result.label = label;
        }
    }
    int votes = counts[result.label];
    result.confidence = (long long)votes * 10000LL / (long long)selected->count;
    result.mean_distance = sums[result.label] / (long long)votes;
    return result;
}

bool query_predict(const Dataset *dataset, const int *features, VoteResult *result) {
    NeighborList selected;
    query_select(dataset, features, NULL, &selected);
    if (selected.count == 0) {
        result->valid = 0;
        return false;
    }
    *result = query_vote(&selected);
    return result->valid != 0;
}

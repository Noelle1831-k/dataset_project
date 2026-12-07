#include "app.h"

static const int PROFILES[5][4] = {
    {90, 25, 90, 45},
    {128, 80, 10, 65},
    {120, 45, 75, 55},
    {118, 70, 30, 75},
    {140, 85, 20, 60},
};

static const char *PROFILE_NAMES[5] = {
    "classical", "electronic", "jazz", "pop", "rock"
};

int distance_to(const Track *track, const int *profile) {
    int bpm_gap = abs(track->bpm - profile[0]);
    int energy_gap = abs(track->energy - profile[1]);
    int acoustic_gap = abs(track->acoustic - profile[2]);
    int valence_gap = abs(track->valence - profile[3]);
    return bpm_gap * 20 + energy_gap * 15 + acoustic_gap * 10 + valence_gap * 10;
}

Prediction classify(const Track *track) {
    Prediction best;
    int scores[5];
    int index = 0;
    int runner = -1;
    best.confidence = -1;
    strcpy(best.genre, "classical");
    for (index = 0; index < 5; index += 1) {
        scores[index] = 10000 - distance_to(track, PROFILES[index]);
        if (scores[index] > best.confidence) {
            best.confidence = scores[index];
            strcpy(best.genre, PROFILE_NAMES[index]);
        }
    }
    for (index = 0; index < 5; index += 1) {
        if (strcmp(PROFILE_NAMES[index], best.genre) != 0 && scores[index] > runner) {
            runner = scores[index];
        }
    }
    best.runner = runner;
    best.margin = best.confidence - runner;
    return best;
}

static int compare_items(const void *left_ptr, const void *right_ptr) {
    const QueryItem *left = (const QueryItem *)left_ptr;
    const QueryItem *right = (const QueryItem *)right_ptr;
    if (left->prediction.confidence != right->prediction.confidence) {
        return right->prediction.confidence - left->prediction.confidence;
    }
    if (left->track.energy != right->track.energy) {
        return right->track.energy - left->track.energy;
    }
    if (left->track.id < right->track.id) {
        return -1;
    }
    if (left->track.id > right->track.id) {
        return 1;
    }
    return 0;
}

int ranked(Store *store, const char *genre_filter, int limit,
           QueryItem *out, int capacity) {
    int maximum = store->count > 0 ? store->count : 1;
    int found = 0;
    int written = 0;
    QueryItem *candidates = (QueryItem *)malloc(
        (size_t)maximum * sizeof(QueryItem));
    if (candidates == NULL) {
        return 0;
    }
    found = matching(store, genre_filter, classify, candidates, maximum);
    qsort(candidates, (size_t)found, sizeof(QueryItem), compare_items);
    while (written < found && written < limit && written < capacity) {
        out[written] = candidates[written];
        written += 1;
    }
    free(candidates);
    return written;
}

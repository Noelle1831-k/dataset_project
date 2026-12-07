#include "common.h"

static const char *const GENRES[] = {
    "rock", "pop", "jazz", "electronic", "hiphop", "classical", "folk", "ambient"
};

bool dom_genre_valid(const char *genre) {
    for (size_t index = 0; index < sizeof(GENRES) / sizeof(GENRES[0]); index++) {
        if (strcmp(genre, GENRES[index]) == 0) {
            return true;
        }
    }
    return false;
}

bool dom_ranges_valid(int64_t confidence, int64_t energy, int64_t tempo) {
    return confidence >= 0 && confidence <= 10000 &&
           energy >= 0 && energy <= 100 && tempo >= 40 && tempo <= 300;
}

void dom_make_track(Track *track, const char *id, const char *genre,
                    int64_t confidence, int64_t energy, int64_t tempo) {
    memset(track, 0, sizeof(*track));
    strncpy(track->id, id, MAX_ID - 1);
    strncpy(track->genre, genre, MAX_GENRE - 1);
    track->confidence = confidence;
    track->energy = energy;
    track->tempo = tempo;
}

void dom_apply_updates(const Track *track, const int64_t *confidence,
                       const int64_t *energy, const int64_t *tempo, Track *out) {
    *out = *track;
    if (confidence != NULL) {
        out->confidence = *confidence;
    }
    if (energy != NULL) {
        out->energy = *energy;
    }
    if (tempo != NULL) {
        out->tempo = *tempo;
    }
}

const char *dom_tier(int64_t confidence) {
    if (confidence >= 8500) {
        return "high";
    }
    if (confidence >= 6500) {
        return "medium";
    }
    return "low";
}

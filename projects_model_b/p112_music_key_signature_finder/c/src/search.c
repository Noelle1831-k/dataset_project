#include "common.h"

static bool srch_better(const Track *left, const Track *right)
{
    if (left->confidence != right->confidence) return left->confidence > right->confidence;
    if (left->note_count != right->note_count) return left->note_count > right->note_count;
    return strcmp(left->id, right->id) < 0;
}

int srch_filter(const Registry *reg, bool mode_set, const char *mode,
                bool tonic_set, int tonic, int min_confidence,
                const Track *out[], int cap)
{
    int index;
    int found = 0;
    for (index = 0; index < reg->count; ++index) {
        const Track *track = &reg->tracks[index];
        if (!track->analyzed) continue;
        if (mode_set && strcmp(track->mode, mode) != 0) continue;
        if (tonic_set && track->tonic != tonic) continue;
        if (track->confidence < min_confidence) continue;
        if (found < cap) out[found] = track;
        ++found;
    }
    return found;
}

int srch_leaderboard(const Registry *reg, int limit, bool mode_set, const char *mode,
                     const Track *out[], int cap)
{
    const Track *eligible[MAX_ENTITIES];
    int count = 0;
    int index;
    int selected;
    for (index = 0; index < reg->count; ++index) {
        const Track *track = &reg->tracks[index];
        if (!track->analyzed) continue;
        if (mode_set && strcmp(track->mode, mode) != 0) continue;
        eligible[count] = track;
        ++count;
    }
    for (index = 1; index < count; ++index) {
        const Track *key = eligible[index];
        int pos = index - 1;
        while (pos >= 0 && srch_better(key, eligible[pos])) {
            eligible[pos + 1] = eligible[pos];
            --pos;
        }
        eligible[pos + 1] = key;
    }
    selected = count < limit ? count : limit;
    for (index = 0; index < selected; ++index) {
        if (index < cap) out[index] = eligible[index];
    }
    return selected;
}

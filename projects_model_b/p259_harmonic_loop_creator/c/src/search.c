#include "common.h"

static int compare_score(const void *left, const void *right) {
    const Loop *const *first = (const Loop *const *)left;
    const Loop *const *second = (const Loop *const *)right;
    int64_t left_score = dom_loop_score(*first);
    int64_t right_score = dom_loop_score(*second);
    if (left_score != right_score) {
        return left_score > right_score ? -1 : 1;
    }
    return strcmp((*first)->id, (*second)->id);
}

void srch_filter(const Registry *reg, const char *quality, int min_beats, int max_beats) {
    const Loop *ordered[MAX_LOOPS];
    int count = reg_collect(reg, ordered, MAX_LOOPS);
    bool found = false;
    for (int index = 0; index < count; ++index) {
        const Loop *loop = ordered[index];
        for (int slot = 0; slot < MAX_SLOTS; ++slot) {
            if (!loop->used[slot]) {
                continue;
            }
            const Chord *chord = &loop->chords[slot];
            if (strcmp(chord->quality, quality) == 0
                && chord->beats >= min_beats && chord->beats <= max_beats) {
                printf("EVENT %s %d degree=%d quality=%s beats=%d\n",
                       loop->id, slot, chord->degree, chord->quality, chord->beats);
                found = true;
            }
        }
    }
    if (!found) {
        printf("NONE\n");
    }
}

void srch_leaderboard(const Registry *reg, int limit) {
    const Loop *ordered[MAX_LOOPS];
    const Loop *eligible[MAX_LOOPS];
    int count = reg_collect(reg, ordered, MAX_LOOPS);
    int eligible_count = 0;
    for (int index = 0; index < count; ++index) {
        if (ordered[index]->chord_count > 0) {
            eligible[eligible_count++] = ordered[index];
        }
    }
    qsort((void *)eligible, (size_t)eligible_count, sizeof(*eligible), compare_score);
    int shown = limit < eligible_count ? limit : eligible_count;
    if (shown == 0) {
        printf("NONE\n");
        return;
    }
    for (int index = 0; index < shown; ++index) {
        const Loop *loop = eligible[index];
        int beats = 0;
        for (int slot = 0; slot < MAX_SLOTS; ++slot) {
            if (loop->used[slot]) {
                beats += loop->chords[slot].beats;
            }
        }
        printf("RANK %d %s score=%lld chords=%d beats=%d\n", index + 1, loop->id,
               (long long)dom_loop_score(loop), loop->chord_count, beats);
    }
}

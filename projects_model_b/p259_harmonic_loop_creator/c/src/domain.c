#include "common.h"

const char *const DOM_QUALITIES[5] = {"maj", "min", "dim", "aug", "sus"};
const int DOM_QUALITY_BONUS[5] = {8, 6, 3, 4, 5};

int dom_quality_index(const char *quality) {
    for (int index = 0; index < 5; ++index) {
        if (strcmp(quality, DOM_QUALITIES[index]) == 0) {
            return index;
        }
    }
    return -1;
}

int64_t dom_chord_points(const Chord *chord) {
    int index = dom_quality_index(chord->quality);
    return (int64_t)chord->beats * 10 + DOM_QUALITY_BONUS[index] + chord->degree % 3;
}

int64_t dom_loop_score(const Loop *loop) {
    int64_t total = 0;
    for (int slot = 0; slot < MAX_SLOTS; ++slot) {
        if (loop->used[slot]) {
            total += dom_chord_points(&loop->chords[slot]);
        }
    }
    return total + loop->tempo / 10 + loop->key;
}

void dom_quality_counts(const Loop *loop, int counts[5]) {
    for (int index = 0; index < 5; ++index) {
        counts[index] = 0;
    }
    for (int slot = 0; slot < MAX_SLOTS; ++slot) {
        if (loop->used[slot]) {
            counts[dom_quality_index(loop->chords[slot].quality)] += 1;
        }
    }
}

bool dom_is_dense(const Loop *loop) {
    int beats = 0;
    int augmented = 0;
    for (int slot = 0; slot < MAX_SLOTS; ++slot) {
        if (loop->used[slot]) {
            beats += loop->chords[slot].beats;
            if (strcmp(loop->chords[slot].quality, "aug") == 0) {
                augmented++;
            }
        }
    }
    return beats > 32 || augmented > 1;
}

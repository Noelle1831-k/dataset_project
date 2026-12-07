#include "common.h"

bool srch_accepts(const Roll *roll, const char *player, int has_player,
                  int64_t minimum, int64_t maximum, const int *face) {
    if (has_player && strcmp(roll->player, player) != 0) {
        return false;
    }
    if (roll->total < minimum || roll->total > maximum) {
        return false;
    }
    if (face != NULL) {
        bool found = false;
        for (int at = 0; at < roll->count; at++) {
            if (roll->values[at] == *face) {
                found = true;
            }
        }
        if (!found) {
            return false;
        }
    }
    return true;
}

int srch_filter(const Roll *rolls, int count, const char *player, int has_player,
                int64_t minimum, int64_t maximum, const int *face,
                int *out_ids, int out_cap) {
    int written = 0;
    for (int at = 0; at < count; at++) {
        if (written >= out_cap) {
            break;
        }
        if (srch_accepts(&rolls[at], player, has_player, minimum, maximum, face)) {
            out_ids[written++] = at;
        }
    }
    return written;
}

static bool rank_before(const Roll *left, const Roll *right) {
    if (left->total != right->total) {
        return left->total > right->total;
    }
    if (left->best != right->best) {
        return left->best > right->best;
    }
    return left->roll_id < right->roll_id;
}

int srch_rank(const Roll *rolls, int count, int top, int *out_ids, int out_cap) {
    int ids[MAX_ROLLS];
    for (int at = 0; at < count; at++) {
        ids[at] = at;
    }
    for (int at = 1; at < count; at++) {
        int key = ids[at];
        int scan = at - 1;
        while (scan >= 0 && rank_before(&rolls[key], &rolls[ids[scan]])) {
            ids[scan + 1] = ids[scan];
            scan -= 1;
        }
        ids[scan + 1] = key;
    }
    int written = 0;
    while (written < count && written < top && written < out_cap) {
        out_ids[written] = ids[written];
        written += 1;
    }
    return written;
}

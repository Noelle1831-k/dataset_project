#include "app.h"

static int comes_before(const Note *left, const Note *right) {
    if (left->score > right->score) {
        return 1;
    }
    if (left->score < right->score) {
        return 0;
    }
    return left->id < right->id;
}

void rank_matches(Note **notes, int count) {
    for (int index = 1; index < count; index += 1) {
        Note *key = notes[index];
        int position = index;
        while (position > 0 && comes_before(key, notes[position - 1])) {
            notes[position] = notes[position - 1];
            position -= 1;
        }
        notes[position] = key;
    }
}

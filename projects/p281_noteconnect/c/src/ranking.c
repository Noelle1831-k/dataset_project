#include "app.h"

bool note_less(const Note *left, const Note *right) {
    if (left->score != right->score) {
        return left->score > right->score;
    }
    if (left->degree != right->degree) {
        return left->degree > right->degree;
    }
    return left->id < right->id;
}

void sort_notes(Note **items, int count) {
    int index = 1;
    while (index < count) {
        Note *current = items[index];
        int cursor = index;
        while (cursor > 0 && note_less(current, items[cursor - 1])) {
            items[cursor] = items[cursor - 1];
            cursor -= 1;
        }
        items[cursor] = current;
        index += 1;
    }
}

int top_k(Note **source, int count, int limit, Note **destination) {
    int index = 0;
    while (index < count) {
        destination[index] = source[index];
        index += 1;
    }
    sort_notes(destination, count);
    if (limit <= 0) {
        return 0;
    }
    return limit < count ? limit : count;
}

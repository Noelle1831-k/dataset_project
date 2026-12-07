#include "app.h"

void remember(Doodle *doodle) {
    int count = doodle->history_count;
    if (count >= MAX_HISTORY) {
        int index = 1;
        while (index < MAX_HISTORY) {
            doodle->history[index - 1] = doodle->history[index];
            index += 1;
        }
        count = MAX_HISTORY - 1;
    }
    doodle->history[count] = doodle->current;
    doodle->history_count = count + 1;
}

const char *undo(Doodle *doodle) {
    int count = doodle->history_count;
    if (count == 0) {
        return "EMPTY_HISTORY";
    }
    count -= 1;
    doodle->current = doodle->history[count];
    doodle->history_count = count;
    return NULL;
}

int depth(const Doodle *doodle) {
    int total = 0;
    int index = 0;
    while (index < doodle->history_count) {
        total += 1;
        index += 1;
    }
    return total;
}

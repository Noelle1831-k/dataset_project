#include "app.h"

int target_pitch(int note, int interval) {
    return (note + interval) % 12;
}

int is_correct_answer(const Exercise *item, int pitch) {
    int expected = target_pitch(item->note, item->interval);
    return pitch == expected;
}

Exercise *find_exercise(Store *store, int id) {
    return store_get(store, id);
}

int query_matching(Store *store, int low, int high, Exercise **rows) {
    int count = 0;
    int index = 0;
    while (index < store->count) {
        Exercise *item = &store->items[index];
        if (item->difficulty >= low && item->difficulty <= high) {
            rows[count] = item;
            count += 1;
        }
        index += 1;
    }
    return count;
}

int count_matching(Store *store, int low, int high) {
    int total = 0;
    int index = 0;
    while (index < store->count) {
        Exercise *item = &store->items[index];
        if (item->difficulty >= low && item->difficulty <= high) {
            total += 1;
        }
        index += 1;
    }
    return total;
}

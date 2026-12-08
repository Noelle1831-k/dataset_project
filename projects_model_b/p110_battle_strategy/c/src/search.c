#include "common.h"

static int compare_units(const void *left_ptr, const void *right_ptr) {
    const Unit *left = (const Unit *)left_ptr;
    const Unit *right = (const Unit *)right_ptr;
    if (left->strength != right->strength) {
        return left->strength > right->strength ? -1 : 1;
    }
    if (left->morale != right->morale) {
        return left->morale > right->morale ? -1 : 1;
    }
    if (left->seq != right->seq) {
        return left->seq < right->seq ? -1 : 1;
    }
    return 0;
}

int srch_filter(const Board *board, int side, int zone, const char *uid,
                Unit *rows, int max_rows) {
    int count = 0;
    for (int i = 0; i < board->count && count < max_rows; i++) {
        const Unit *unit = &board->units[i];
        if (!unit->active) {
            continue;
        }
        if (side >= 0 && unit->side != side) {
            continue;
        }
        if (zone > 0 && unit->zone != zone) {
            continue;
        }
        if (uid != NULL && strcmp(unit->uid, uid) != 0) {
            continue;
        }
        rows[count] = *unit;
        count++;
    }
    return count;
}

void srch_sort(Unit *rows, int count) {
    if (count > 1) {
        qsort(rows, (size_t)count, sizeof(Unit), compare_units);
    }
}

int srch_topk(Unit *rows, int count, int limit) {
    (void)rows;
    if (limit <= 0 || count <= limit) {
        return count;
    }
    return limit;
}

int srch_strongest(const Unit *rows, int count) {
    int best = -1;
    for (int i = 0; i < count; i++) {
        if (best < 0 || compare_units(&rows[i], &rows[best]) < 0) {
            best = i;
        }
    }
    return best;
}

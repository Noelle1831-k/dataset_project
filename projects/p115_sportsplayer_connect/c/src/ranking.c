#include "app.h"

#define SPAN 10
#define OVERLAP_WEIGHT 2
#define PROXIMITY_WEIGHT 100

int score_of(int overlap, int gap) {
    int proximity = SPAN - gap;
    if (proximity < 0) {
        proximity = 0;
    }
    return overlap * OVERLAP_WEIGHT + proximity * PROXIMITY_WEIGHT;
}

int row_before(const Row *first, const Row *second) {
    if (first->score != second->score) {
        return first->score > second->score;
    }
    if (first->overlap != second->overlap) {
        return first->overlap > second->overlap;
    }
    if (first->gap != second->gap) {
        return first->gap < second->gap;
    }
    return strcmp(first->pid, second->pid) < 0;
}

void sort_rows(Row *rows, int count) {
    for (int i = 1; i < count; i++) {
        Row current = rows[i];
        int pos = i - 1;
        while (pos >= 0 && row_before(&current, &rows[pos])) {
            rows[pos + 1] = rows[pos];
            pos -= 1;
        }
        rows[pos + 1] = current;
    }
}

int take_top(const Row *rows, int count, int limit, Row *out) {
    if (limit <= 0) {
        return 0;
    }
    int used = 0;
    for (int i = 0; i < count; i++) {
        Row row = rows[i];
        int pos = 0;
        while (pos < used && !row_before(&row, &out[pos])) {
            pos += 1;
        }
        if (pos >= limit) {
            continue;
        }
        if (used < limit) {
            used += 1;
        }
        for (int j = used - 1; j > pos; j--) {
            out[j] = out[j - 1];
        }
        out[pos] = row;
    }
    return used;
}

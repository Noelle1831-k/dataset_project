#include "common.h"

static int64_t best_value(const Racer *racer) {
    return racer->best > 0 ? racer->best : 1000000000LL;
}

static int compare_rows(const Racer *left, const Racer *right, const char *mode) {
    if (strcmp(mode, "id") == 0) {
        return strcmp(left->id, right->id);
    }
    int64_t primary = 0;
    if (strcmp(mode, "best") == 0) {
        primary = best_value(left) - best_value(right);
    } else if (strcmp(mode, "speed") == 0) {
        primary = right->speed - left->speed;
    } else if (strcmp(mode, "grip") == 0) {
        primary = right->grip - left->grip;
    } else {
        primary = right->points - left->points;
    }
    if (primary != 0) {
        return primary < 0 ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

static void sort_rows(Selection *selection, const char *mode) {
    for (int index = 1; index < selection->count; ++index) {
        const Racer *current = selection->rows[index];
        int move = index;
        while (move > 0 && compare_rows(current, selection->rows[move - 1], mode) < 0) {
            selection->rows[move] = selection->rows[move - 1];
            move -= 1;
        }
        selection->rows[move] = current;
    }
}

int srch_select(const Registry *registry, int64_t min_speed, const char *car, int64_t top,
                const char *sort_key, Selection *selection) {
    selection->rows = NULL;
    selection->count = 0;
    int matched = 0;
    for (int index = 0; index < registry->count; ++index) {
        const Racer *racer = &registry->items[index];
        if (racer->speed < min_speed) {
            continue;
        }
        if (car != NULL && strcmp(racer->car, car) != 0) {
            continue;
        }
        matched += 1;
    }
    if (matched == 0) {
        return 1;
    }
    selection->rows = (const Racer **)malloc((size_t)matched * sizeof(const Racer *));
    if (selection->rows == NULL) {
        return 0;
    }
    int cursor = 0;
    for (int index = 0; index < registry->count; ++index) {
        const Racer *racer = &registry->items[index];
        if (racer->speed < min_speed) {
            continue;
        }
        if (car != NULL && strcmp(racer->car, car) != 0) {
            continue;
        }
        selection->rows[cursor] = racer;
        cursor += 1;
    }
    selection->count = matched;
    sort_rows(selection, sort_key);
    if (top > 0 && selection->count > top) {
        selection->count = (int)top;
    }
    return 1;
}

void srch_free(Selection *selection) {
    free(selection->rows);
    selection->rows = NULL;
    selection->count = 0;
}

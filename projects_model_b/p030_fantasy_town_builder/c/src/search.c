#include "common.h"

static int compare_ids(const void *left, const void *right) {
    const Building *a = left;
    const Building *b = right;
    return strcmp(a->id, b->id);
}

static int compare_key(const Building *left, const Building *right, const char *key) {
    if (strcmp(key, "id") == 0) {
        return strcmp(left->id, right->id);
    }
    if (strcmp(key, "tier") == 0) {
        return left->tier < right->tier ? -1 : (left->tier > right->tier ? 1 : 0);
    }
    i64 a = dom_value(left);
    i64 b = dom_value(right);
    return a < b ? -1 : (a > b ? 1 : 0);
}

int srch_filtered(const Registry *registry, const char *type, i64 tier, Building *rows) {
    int count = 0;
    for (int index = 0; index < registry->count; index++) {
        const Building *item = &registry->items[index];
        if (strcmp(type, "all") != 0 && strcmp(item->type, type) != 0) {
            continue;
        }
        if (tier != 0 && item->tier != tier) {
            continue;
        }
        rows[count++] = *item;
    }
    return count;
}

static void stable_key_order(Building *rows, int count, const char *key, bool descending) {
    for (int index = 1; index < count; index++) {
        Building temp = rows[index];
        int cursor = index - 1;
        while (cursor >= 0) {
            int order = compare_key(&rows[cursor], &temp, key);
            bool after = descending ? order < 0 : order > 0;
            if (!after) {
                break;
            }
            rows[cursor + 1] = rows[cursor];
            cursor--;
        }
        rows[cursor + 1] = temp;
    }
}

void srch_order(Building *rows, int count, const char *key, bool descending) {
    qsort(rows, (size_t)count, sizeof(Building), compare_ids);
    stable_key_order(rows, count, key, descending);
}

int srch_leaderboard(const Registry *registry, i64 limit, Building *rows) {
    int count = 0;
    reg_all(registry, rows, &count);
    stable_key_order(rows, count, "value", true);
    stable_key_order(rows, count, "tier", true);
    int wanted = limit < count ? (int)limit : count;
    return wanted;
}

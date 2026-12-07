#include "common.h"

static int compare_warlords(const void *left, const void *right) {
    const Warlord *first = (const Warlord *)left;
    const Warlord *second = (const Warlord *)right;
    int64_t first_power = dom_power(first);
    int64_t second_power = dom_power(second);
    if (first_power > second_power) {
        return -1;
    }
    if (first_power < second_power) {
        return 1;
    }
    if (first->ident < second->ident) {
        return -1;
    }
    if (first->ident > second->ident) {
        return 1;
    }
    return 0;
}

void srch_sort(Warlord *rows, int count) {
    qsort(rows, (size_t)count, sizeof(Warlord), compare_warlords);
}

static int collect_active(const Registry *reg, Warlord *out) {
    int count = 0;
    for (int index = 0; index < reg->count; index++) {
        if (dom_is_active(&reg->items[index])) {
            out[count] = reg->items[index];
            count++;
        }
    }
    srch_sort(out, count);
    return count;
}

int srch_filter(const Registry *reg, Terrain terrain, int64_t minimum,
                Warlord *out, int capacity) {
    Warlord active[WR_CAPACITY];
    int active_count = collect_active(reg, active);
    int count = 0;
    for (int index = 0; index < active_count && count < capacity; index++) {
        if (active[index].terrain == terrain
            && dom_power(&active[index]) >= minimum) {
            out[count] = active[index];
            count++;
        }
    }
    return count;
}

int srch_leaderboard(const Registry *reg, int limit, Warlord *out,
                     int capacity) {
    Warlord active[WR_CAPACITY];
    int active_count = collect_active(reg, active);
    int count = active_count < limit ? active_count : limit;
    if (count > capacity) {
        count = capacity;
    }
    for (int index = 0; index < count; index++) {
        out[index] = active[index];
    }
    return count;
}

#include "common.h"

int64_t dom_util_bp(int64_t spent, int64_t budget) {
    if (budget <= 0) {
        return spent == 0 ? 0 : 10000;
    }
    return (spent * 10000) / budget;
}

const char *dom_status_of(int64_t spent, int64_t budget) {
    if (spent > budget) {
        return "over";
    }
    if (spent == budget) {
        return "exact";
    }
    return "under";
}

int64_t dom_overspend_of(int64_t spent, int64_t budget) {
    int64_t gap = spent - budget;
    return gap > 0 ? gap : 0;
}

int64_t dom_remaining_of(int64_t spent, int64_t budget) {
    int64_t gap = budget - spent;
    return gap > 0 ? gap : 0;
}

void dom_snapshot_of(const Category *category, Snapshot *out) {
    memcpy(out->name, category->name, sizeof(out->name));
    out->budget = category->budget;
    out->spent = category->spent;
    out->count = category->count;
}

void dom_restore_category(const Snapshot *snapshot, Category *out) {
    memcpy(out->name, snapshot->name, sizeof(out->name));
    out->budget = snapshot->budget;
    out->spent = snapshot->spent;
    out->count = snapshot->count;
}

#include "app.h"

bool compare_rows(const Vendor *left, const Vendor *right) {
    if (left->score != right->score) {
        return left->score > right->score;
    }
    if (left->spend != right->spend) {
        return left->spend > right->spend;
    }
    return left->id < right->id;
}

void sort_rows(Vendor **rows, int count) {
    int index = 1;
    while (index < count) {
        Vendor *current = rows[index];
        int hole = index;
        while (hole > 0 && compare_rows(current, rows[hole - 1])) {
            rows[hole] = rows[hole - 1];
            hole -= 1;
        }
        rows[hole] = current;
        index += 1;
    }
}

int top_vendors(Store *store, const TopArgs *args, Vendor **out, int cap) {
    int collected = 0;
    int index = 0;
    while (index < store->count) {
        Vendor *vendor = &store->items[index];
        if (args->filtered && vendor->tier != args->tier) {
            index += 1;
            continue;
        }
        if (collected < cap) {
            out[collected] = vendor;
            collected += 1;
        }
        index += 1;
    }
    sort_rows(out, collected);
    if (args->limit < collected) {
        collected = args->limit;
    }
    return collected;
}

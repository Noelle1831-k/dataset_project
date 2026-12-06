#include "app.h"

int collect_spends(const State *state, CatSpend items[], int capacity) {
    int count = 0;
    int index = 0;
    while (index < state->txn_count) {
        const Txn *row = &state->txns[index];
        index++;
        if (strcmp(row->kind, "EX") != 0) {
            continue;
        }
        int found = -1;
        int scan = 0;
        while (scan < count) {
            if (strcmp(items[scan].cat, row->cat) == 0) {
                found = scan;
                break;
            }
            scan++;
        }
        if (found >= 0) {
            items[found].spent += row->amount;
        } else if (count < capacity) {
            strcpy(items[count].cat, row->cat);
            items[count].spent = row->amount;
            count++;
        }
    }
    return count;
}

void sort_spends(CatSpend items[], int count) {
    int outer = 1;
    while (outer < count) {
        CatSpend key = items[outer];
        int inner = outer - 1;
        while (inner >= 0) {
            int order = items[inner].spent < key.spent ||
                        (items[inner].spent == key.spent &&
                         strcmp(items[inner].cat, key.cat) > 0);
            if (!order) {
                break;
            }
            items[inner + 1] = items[inner];
            inner--;
        }
        items[inner + 1] = key;
        outer++;
    }
}

long long basis_points(long long spent, long long limit) {
    if (limit <= 0) {
        return -1;
    }
    return spent * 10000LL / limit;
}

const char *budget_status(long long spent, long long limit) {
    if (limit <= 0) {
        return "NONE";
    }
    if (spent > limit) {
        return "OVER";
    }
    if (spent * 10000LL >= limit * 9000LL) {
        return "WATCH";
    }
    return "OK";
}

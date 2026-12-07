#include "app.h"

#define RANK_BASIS 10000LL

long long rank_speed_bp(const Leg *leg) {
    if (leg->dur <= 0) {
        return 0;
    }
    return leg->dist * RANK_BASIS / leg->dur;
}

bool rank_faster(const Leg *left, const Leg *right) {
    long long lhs = left->dist * right->dur;
    long long rhs = right->dist * left->dur;
    if (lhs != rhs) {
        return lhs > rhs;
    }
    if (left->dur != right->dur) {
        return left->dur < right->dur;
    }
    return left->id < right->id;
}

int rank_top(const Store *store, int mode, long long k, Leg *out, int cap) {
    int count = store_by_mode(store, mode, out, cap);
    for (int i = 1; i < count; i += 1) {
        Leg current = out[i];
        int j = i - 1;
        while (j >= 0 && rank_faster(&current, &out[j])) {
            out[j + 1] = out[j];
            j -= 1;
        }
        out[j + 1] = current;
    }
    long long taken = k;
    if (taken > (long long)count) {
        taken = (long long)count;
    }
    return (int)taken;
}

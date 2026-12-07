#include "app.h"

static Leg route_scratch[CAPACITY];

static bool route_better(const RouteResult *cand, const RouteResult *best) {
    if (!best->found) {
        return true;
    }
    if (cand->dur != best->dur) {
        return cand->dur < best->dur;
    }
    if (cand->count != best->count) {
        return cand->count < best->count;
    }
    for (int i = 0; i < cand->count; i += 1) {
        if (cand->ids[i] != best->ids[i]) {
            return cand->ids[i] < best->ids[i];
        }
    }
    return cand->dist < best->dist;
}

int query_list(const Store *store, int mode, long long limit, Leg *out, int cap) {
    int count = 0;
    for (int i = 0; i < store->size && count < cap; i += 1) {
        const Leg *leg = &store->legs[i];
        if (leg->mode != mode) {
            continue;
        }
        if (leg->dist > limit) {
            continue;
        }
        out[count] = *leg;
        count += 1;
    }
    return count;
}

bool query_route(const Store *store, const char *src, const char *dst, RouteResult *out) {
    out->found = false;
    out->count = 0;
    out->dur = 0;
    out->dist = 0;
    int total = store_ordered(store, route_scratch, CAPACITY);
    for (int i = 0; i < total; i += 1) {
        const Leg *first = &route_scratch[i];
        if (strcmp(first->src, src) != 0 || strcmp(first->dst, dst) != 0) {
            continue;
        }
        RouteResult cand;
        cand.found = true;
        cand.count = 1;
        cand.ids[0] = first->id;
        cand.dur = first->dur;
        cand.dist = first->dist;
        if (route_better(&cand, out)) {
            *out = cand;
        }
    }
    for (int i = 0; i < total; i += 1) {
        const Leg *first = &route_scratch[i];
        if (strcmp(first->src, src) != 0) {
            continue;
        }
        for (int j = 0; j < total; j += 1) {
            const Leg *second = &route_scratch[j];
            if (second->id == first->id) {
                continue;
            }
            if (strcmp(second->src, first->dst) != 0 || strcmp(second->dst, dst) != 0) {
                continue;
            }
            RouteResult cand;
            cand.found = true;
            cand.count = 2;
            cand.ids[0] = first->id;
            cand.ids[1] = second->id;
            cand.dur = first->dur + second->dur;
            cand.dist = first->dist + second->dist;
            if (route_better(&cand, out)) {
                *out = cand;
            }
        }
    }
    return out->found;
}

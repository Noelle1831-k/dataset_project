#include "app.h"

int expect_of(const int *args, int n) {
    long long acc = 0;
    for (int i = 0; i < n; i++) {
        int v = args[i];
        int av = v >= 0 ? v : -v;
        int sign = v >= 0 ? 1 : 0;
        acc = (acc * 131 + av + sign * 3 + 7) % MODULUS;
    }
    long long t = acc;
    int steps = 0;
    while (t > 0) {
        acc = (acc + (t % 10)) % MODULUS;
        t /= 10;
        steps++;
        if (steps >= 5) {
            break;
        }
    }
    return (int)acc;
}

void case_fill(Case *c, int next_id, int kind, int weight, const int *args, int arity) {
    snprintf(c->cid, sizeof(c->cid), "C%d", next_id);
    c->kind = kind;
    c->weight = weight;
    c->arity = arity;
    for (int i = 0; i < arity; i++) {
        c->args[i] = args[i];
    }
    c->expected = expect_of(args, arity);
}

Suite *store_find(Store *store, const char *name) {
    for (int i = 0; i < store->suite_count; i++) {
        if (strcmp(store->suites[i].name, name) == 0) {
            return &store->suites[i];
        }
    }
    return NULL;
}

bool store_put(Store *store, const Suite *suite) {
    if (store->suite_count >= MAX_SUITES) {
        return false;
    }
    store->suites[store->suite_count] = *suite;
    store->suite_count += 1;
    return true;
}

Case *suite_find(Suite *suite, const char *cid) {
    for (int i = 0; i < suite->case_count; i++) {
        if (strcmp(suite->cases[i].cid, cid) == 0) {
            return &suite->cases[i];
        }
    }
    return NULL;
}

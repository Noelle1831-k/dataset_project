#include "app.h"

static int compare_rank(const void *left, const void *right) {
    const Rule *a = (const Rule *)left;
    const Rule *b = (const Rule *)right;
    int risk_a = rule_risk(a);
    int risk_b = rule_risk(b);
    if (risk_a != risk_b) {
        return risk_a < risk_b ? 1 : -1;
    }
    if (a->rid != b->rid) {
        return a->rid < b->rid ? -1 : 1;
    }
    return 0;
}

void cmd_top(Store *store, int k, char *out, int cap) {
    if (k <= 0) {
        snprintf(out, (size_t)cap, "ERR BAD_K");
        return;
    }
    Rule copy[CAPACITY];
    int count = store->current.count;
    int index = 0;
    while (index < count) {
        copy[index] = store->current.rules[index];
        index += 1;
    }
    qsort(copy, (size_t)count, sizeof(Rule), compare_rank);
    int limit = k < count ? k : count;
    int len = snprintf(out, (size_t)cap, "TOP %d", limit);
    index = 0;
    while (index < limit) {
        if (len < cap) {
            len += snprintf(out + len, (size_t)(cap - len), " %d:%s:%d",
                            copy[index].rid, copy[index].name, rule_risk(&copy[index]));
        }
        index += 1;
    }
}

int position_of(const Store *store, int rid) {
    Rule copy[CAPACITY];
    int count = store->current.count;
    int index = 0;
    while (index < count) {
        copy[index] = store->current.rules[index];
        index += 1;
    }
    qsort(copy, (size_t)count, sizeof(Rule), compare_rank);
    index = 0;
    while (index < count) {
        if (copy[index].rid == rid) {
            return index + 1;
        }
        index += 1;
    }
    return 0;
}

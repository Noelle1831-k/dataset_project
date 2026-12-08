#include "common.h"

static int before(const Client *left, const Client *right, const char *mode) {
    if (strcmp(mode, "budget") == 0) {
        if (left->budget != right->budget) {
            return left->budget > right->budget;
        }
    } else if (strcmp(mode, "score") == 0) {
        int64_t left_score = dom_score(left);
        int64_t right_score = dom_score(right);
        if (left_score != right_score) {
            return left_score > right_score;
        }
    }
    return strcmp(left->cid, right->cid) < 0;
}

int srch_match(const Client *client, const FilterSpec *spec) {
    if (spec->has_risk && client->risk != spec->risk) {
        return 0;
    }
    if (spec->has_min && client->budget < spec->min_budget) {
        return 0;
    }
    if (spec->has_max && client->budget > spec->max_budget) {
        return 0;
    }
    if (spec->has_product && client->alloc[spec->product] <= 0) {
        return 0;
    }
    return 1;
}

int srch_filter(Registry *registry, const FilterSpec *spec, Client **out, int max_clients) {
    int count = reg_ordered(registry, out, max_clients);
    int kept = 0;
    for (int i = 0; i < count; i += 1) {
        if (srch_match(out[i], spec)) {
            out[kept] = out[i];
            kept += 1;
        }
    }
    for (int i = 1; i < kept; i += 1) {
        Client *key = out[i];
        int j = i - 1;
        while (j >= 0 && before(key, out[j], spec->sort)) {
            out[j + 1] = out[j];
            j -= 1;
        }
        out[j + 1] = key;
    }
    if (spec->has_limit && kept > spec->limit) {
        kept = spec->limit;
    }
    return kept;
}

int srch_top(Registry *registry, int k, Client **out, int max_clients) {
    int count = reg_ordered(registry, out, max_clients);
    for (int i = 1; i < count; i += 1) {
        Client *key = out[i];
        int j = i - 1;
        while (j >= 0 && before(key, out[j], "score")) {
            out[j + 1] = out[j];
            j -= 1;
        }
        out[j + 1] = key;
    }
    if (count > k) {
        count = k;
    }
    return count;
}

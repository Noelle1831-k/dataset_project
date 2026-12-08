#include "common.hpp"

#include <algorithm>

using namespace std;
using namespace engine;

static bool id_less(const Client *left, const Client *right) {
    return left->cid < right->cid;
}

static bool compare_clients(const Client *left, const Client *right, const string &mode) {
    if (mode == "budget" && left->budget != right->budget) {
        return left->budget > right->budget;
    }
    if (mode == "score" && dom_score(*left) != dom_score(*right)) {
        return dom_score(*left) > dom_score(*right);
    }
    return id_less(left, right);
}

bool engine::srch_match(const Client &client, const FilterSpec &spec) {
    if (spec.hasRisk && client.risk != spec.risk) {
        return false;
    }
    if (spec.hasMin && client.budget < spec.minBudget) {
        return false;
    }
    if (spec.hasMax && client.budget > spec.maxBudget) {
        return false;
    }
    if (spec.hasProduct && client.alloc[static_cast<size_t>(spec.product)] <= 0) {
        return false;
    }
    return true;
}

vector<const Client *> engine::srch_filter(const Registry &registry, const FilterSpec &spec) {
    vector<const Client *> rows;
    for (const Client *client : reg_ordered(registry)) {
        if (srch_match(*client, spec)) {
            rows.push_back(client);
        }
    }
    const string mode = spec.sort;
    sort(rows.begin(), rows.end(), [&mode](const Client *left, const Client *right) {
        return compare_clients(left, right, mode);
    });
    if (spec.hasLimit && static_cast<int>(rows.size()) > spec.limit) {
        rows.resize(static_cast<size_t>(spec.limit));
    }
    return rows;
}

vector<const Client *> engine::srch_top(const Registry &registry, int k) {
    vector<const Client *> rows = reg_ordered(registry);
    sort(rows.begin(), rows.end(), [](const Client *left, const Client *right) {
        if (dom_score(*left) != dom_score(*right)) {
            return dom_score(*left) > dom_score(*right);
        }
        return id_less(left, right);
    });
    if (static_cast<int>(rows.size()) > k) {
        rows.resize(static_cast<size_t>(k));
    }
    return rows;
}

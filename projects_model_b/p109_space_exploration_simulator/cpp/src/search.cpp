#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
bool compare_value(int left, int right, Compare op) {
    if (op == Compare::Lt) return left < right;
    if (op == Compare::Le) return left <= right;
    if (op == Compare::Gt) return left > right;
    if (op == Compare::Ge) return left >= right;
    return left == right;
}
}

vector<const Planet *> srch::filter(const Registry &registry, Field field,
                                    Compare op, int value) {
    vector<const Planet *> rows;
    for (const Planet *planet : registry.sorted_planets()) {
        if (compare_value(dom::field_value(*planet, field), value, op)) {
            rows.push_back(planet);
        }
    }
    return rows;
}

vector<const Planet *> srch::leaderboard(const Registry &registry, Field field,
                                         int limit) {
    vector<const Planet *> rows = registry.sorted_planets();
    sort(rows.begin(), rows.end(), [field](const Planet *left, const Planet *right) {
        int left_value = dom::field_value(*left, field);
        int right_value = dom::field_value(*right, field);
        if (left_value != right_value) return left_value > right_value;
        return left->pid < right->pid;
    });
    if (static_cast<int>(rows.size()) > limit) {
        rows.resize(static_cast<size_t>(limit));
    }
    return rows;
}

pair<int, int> srch::metric_span(const Registry &registry, Field field) {
    auto rows = registry.sorted_planets();
    if (rows.empty()) return {0, 0};
    int low = dom::field_value(*rows.front(), field);
    int high = low;
    for (const Planet *planet : rows) {
        int value = dom::field_value(*planet, field);
        low = min(low, value);
        high = max(high, value);
    }
    return {low, high};
}

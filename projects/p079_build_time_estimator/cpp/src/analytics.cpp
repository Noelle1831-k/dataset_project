#include "app.hpp"

#include <algorithm>
#include <string>
#include <vector>

using namespace std;

string grade_for(ll elapsed) {
    if (elapsed < 10000) {
        return "FAST";
    }
    if (elapsed < 60000) {
        return "NORMAL";
    }
    if (elapsed < 300000) {
        return "SLOW";
    }
    return "EXTREME";
}

Metrics metrics_for(const Item &item) {
    Metrics result;
    result.compile_ms = item.loc * item.complexity / 50 + item.modules * 180 + 400;
    result.link_ms = item.modules * 220 + (item.loc / 100) * 30 + 150;
    result.test_ms = item.loc * item.complexity / 120 + item.modules * 70 + 200;
    result.raw = result.compile_ms + result.link_ms + result.test_ms;
    result.elapsed = (result.raw + item.team - 1) / item.team;
    result.grade = grade_for(result.elapsed);
    return result;
}

string cmd_est(const Store &store, const vector<string> &args) {
    if (args.size() != 1 || !valid_id(args[0])) {
        return "ERR ARG";
    }
    const Item *found = NULL;
    for (size_t i = 0; i < store.items.size(); ++i) {
        if (store.items[i].id == args[0]) {
            found = &store.items[i];
            break;
        }
    }
    if (found == NULL) {
        return "ERR NOT_FOUND";
    }
    Metrics metric = metrics_for(*found);
    return "OK EST " + found->id + " " + to_string(metric.compile_ms) + " " +
           to_string(metric.link_ms) + " " + to_string(metric.test_ms) + " " +
           to_string(metric.raw) + " " + to_string(metric.elapsed) + " " + metric.grade;
}

ll median_of(const vector<ll> &values) {
    if (values.empty()) {
        return 0;
    }
    vector<ll> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t n = ordered.size();
    size_t mid = n / 2;
    if (n % 2 == 1) {
        return ordered[mid];
    }
    return (ordered[mid - 1] + ordered[mid]) / 2;
}

string cmd_stats(const Store &store, const vector<string> &args) {
    if (!args.empty()) {
        return "ERR ARG";
    }
    vector<ll> values;
    int fast = 0;
    int normal = 0;
    int slow = 0;
    int extreme = 0;
    for (size_t i = 0; i < store.items.size(); ++i) {
        Metrics metric = metrics_for(store.items[i]);
        values.push_back(metric.elapsed);
        if (metric.grade == "FAST") {
            fast += 1;
        } else if (metric.grade == "NORMAL") {
            normal += 1;
        } else if (metric.grade == "SLOW") {
            slow += 1;
        } else {
            extreme += 1;
        }
    }
    size_t n = values.size();
    if (n == 0) {
        return "OK STATS 0 0 0 0 0 0 0 0 0 0";
    }
    ll total = 0;
    ll low = values[0];
    ll high = values[0];
    for (size_t i = 0; i < n; ++i) {
        total += values[i];
        low = min(low, values[i]);
        high = max(high, values[i]);
    }
    ll mean = total / static_cast<ll>(n);
    ll median = median_of(values);
    return "OK STATS " + to_string(n) + " " + to_string(total) + " " +
           to_string(mean) + " " + to_string(median) + " " + to_string(low) + " " +
           to_string(high) + " " + to_string(fast) + " " + to_string(normal) + " " +
           to_string(slow) + " " + to_string(extreme);
}

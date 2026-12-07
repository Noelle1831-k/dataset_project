#include "common.hpp"

using namespace std;
using namespace engine;

MetricsCalculator::MetricsCalculator(const Registry &registry) : registry_(registry) {}

i64 MetricsCalculator::mean(const vector<i64> &values) const {
    if (values.empty()) {
        return 0;
    }
    i64 total = 0;
    for (size_t i = 0; i < values.size(); ++i) {
        total += values[i];
    }
    return total / static_cast<i64>(values.size());
}

i64 MetricsCalculator::median(const vector<i64> &values) const {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    const size_t mid = ordered.size() / 2;
    if (ordered.size() % 2 == 1) {
        return ordered[mid];
    }
    return (ordered[mid - 1] + ordered[mid]) / 2;
}

i64 MetricsCalculator::maximum(const vector<i64> &values) const {
    if (values.empty()) {
        return 0;
    }
    i64 best = values[0];
    for (size_t i = 1; i < values.size(); ++i) {
        if (values[i] > best) {
            best = values[i];
        }
    }
    return best;
}

i64 MetricsCalculator::percentile(const vector<i64> &values, i64 pct) const {
    if (values.empty()) {
        return 0;
    }
    i64 bounded = pct;
    if (bounded < 0) {
        bounded = 0;
    }
    if (bounded > 100) {
        bounded = 100;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    i64 rank = (bounded * static_cast<i64>(ordered.size()) + 99) / 100;
    if (rank < 1) {
        rank = 1;
    }
    if (rank > static_cast<i64>(ordered.size())) {
        rank = static_cast<i64>(ordered.size());
    }
    return ordered[static_cast<size_t>(rank - 1)];
}

i64 MetricsCalculator::spread(const vector<i64> &values) const {
    if (values.empty()) {
        return 0;
    }
    const i64 high = maximum(values);
    i64 low = values[0];
    for (size_t i = 1; i < values.size(); ++i) {
        if (values[i] < low) {
            low = values[i];
        }
    }
    return high - low;
}

string MetricsCalculator::render_stats(const Match &match, const JournalLog &journal) const {
    (void)journal;
    const vector<i64> values = registry_.discipline_values();
    const string top = registry_.top();
    string line = "STATS flags=" + jr_int(match.flags) + " fouls=" + jr_int(match.fouls) +
                  " cards=" + jr_int(match.cards) + " goals=" + jr_int(match.goals) +
                  " alerts=" + jr_int(match.alerts) + " mean=" + jr_int(mean(values)) +
                  " median=" + jr_int(median(values)) + " max=" + jr_int(maximum(values)) +
                  " top=" + (top.empty() ? string("-") : top);
    return line;
}

string MetricsCalculator::render_query(i64 hits, const string &field,
                                       const string &value) const {
    return "QUERY " + jr_int(hits) + " " + field + "=" + value;
}

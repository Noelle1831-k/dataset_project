#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine {

i64 integerMean(const vector<i64> &values) {
    if (values.empty()) return 0;
    i64 total = 0;
    for (i64 value : values) total += value;
    return total / static_cast<i64>(values.size());
}

i64 integerMedian(const vector<i64> &values) {
    if (values.empty()) return 0;
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t middle = ordered.size() / 2;
    if (ordered.size() % 2 == 1) return ordered[middle];
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

pair<int, i64> leadingColor(const GameState &state) {
    int best_color = 1;
    i64 best_cleared = state.cleared.count(1) ? state.cleared.at(1) : 0;
    for (int color = 2; color <= state.colors; color += 1) {
        auto found = state.cleared.find(color);
        i64 amount = found == state.cleared.end() ? 0 : found->second;
        if (amount > best_cleared) {
            best_color = color;
            best_cleared = amount;
        }
    }
    return {best_color, best_cleared};
}

string buildReport(const GameState &state) {
    i64 best = 0;
    if (!state.gains.empty()) best = *max_element(state.gains.begin(), state.gains.end());
    auto top = leadingColor(state);
    return "REPORT score=" + to_string(state.score) +
           " moves=" + to_string(state.moves) +
           " level=" + to_string(levelFor(state.score)) +
           " total=" + to_string(state.total_cleared) +
           " max_cascade=" + to_string(state.max_cascade) +
           " avg=" + to_string(integerMean(state.gains)) +
           " median=" + to_string(integerMedian(state.gains)) +
           " best=" + to_string(best) +
           " top_color=" + to_string(top.first) +
           " top_cleared=" + to_string(top.second);
}

}  // namespace engine

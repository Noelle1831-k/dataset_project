#include "app.hpp"

using namespace std;

string cmd_stats(Store &store, const vector<string> &tokens) {
    if (tokens.size() != 1) {
        return "ERR ARG";
    }
    vector<Scale> scales = store.all_sorted();
    int count = static_cast<int>(scales.size());
    if (count == 0) {
        return "STATS 0 0 0 0 0 -1 0";
    }
    int degrees_total = 0;
    int span_sum = 0;
    vector<int> spans;
    int root_counts[12] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    for (int index = 0; index < count; index += 1) {
        degrees_total += scales[index].degrees();
        int span = scales[index].span();
        span_sum += span;
        spans.push_back(span);
        root_counts[scales[index].root] += 1;
    }
    int span_mean = span_sum / count;
    sort(spans.begin(), spans.end());
    int median = 0;
    if (count % 2 == 1) {
        median = spans[count / 2];
    } else {
        median = (spans[count / 2 - 1] + spans[count / 2]) / 2;
    }
    int top_root = -1;
    int best_count = 0;
    for (int root = kRootMin; root <= kRootMax; root += 1) {
        int tally = root_counts[root];
        if (tally > best_count) {
            best_count = tally;
            top_root = root;
        }
    }
    int top_span = spans[count - 1];
    return "STATS " + to_string(count) + " " + to_string(degrees_total) + " " + to_string(span_sum) + " " +
           to_string(span_mean) + " " + to_string(median) + " " + to_string(top_root) + " " + to_string(top_span);
}

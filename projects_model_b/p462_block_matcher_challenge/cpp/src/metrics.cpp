#include "common.hpp"

using namespace std;
using namespace engine;

Metrics::Metrics(const Repository &repository) : repository_(repository) {}

vector<i64> Metrics::counts() const {
    return repository_.color_counts();
}

i64 Metrics::mean_x100(const vector<i64> &values) const {
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    if (values.empty()) {
        return 0;
    }
    return total * 100 / static_cast<i64>(values.size());
}

i64 Metrics::spread(const vector<i64> &values) const {
    if (values.empty()) {
        return 0;
    }
    const auto limits = minmax_element(values.begin(), values.end());
    return *limits.second - *limits.first;
}

string Metrics::render() const {
    const SummaryState state = repository_.summary_state();
    const vector<i64> values = counts();
    const string ranking = format_ranking(rank_colors(values), 3);
    return "OK REPORT status=" + state.status + " size=" +
           to_string(state.size) + " colors=" + to_string(state.colors) +
           " moves_left=" + to_string(state.moves_left) + " score=" +
           to_string(state.score) + " cleared=" + to_string(state.cleared) +
           " target=" + to_string(state.target) + " mean_x100=" +
           to_string(mean_x100(values)) + " median=" +
           to_string(median_value(values)) + " p90=" +
           to_string(nearest_percentile(values, 90)) + " span=" +
           to_string(spread(values)) + " max_combo=" +
           to_string(repository_.max_combo) + " top=" + ranking;
}

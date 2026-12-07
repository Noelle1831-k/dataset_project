#include "common.hpp"

namespace engine {

using namespace std;

i64 met_trunc_div(i64 total, i64 count) {
    i64 magnitude = total < 0 ? -total : total;
    i64 quotient = magnitude / count;
    return total < 0 ? -quotient : quotient;
}

Stats met_compute_stats(const vector<Sample> &items) {
    Stats stats;
    vector<i64> values;
    values.reserve(items.size());
    for (const Sample &item : items) values.push_back(item.value);
    sort(values.begin(), values.end());
    stats.n = values.size();
    for (i64 value : values) stats.sum += value;
    stats.minimum = values.front();
    stats.maximum = values.back();
    stats.mean = met_trunc_div(stats.sum, static_cast<i64>(stats.n));
    stats.p25 = values[static_cast<size_t>(((stats.n - 1) * 25) / 100)];
    stats.median = values[static_cast<size_t>(((stats.n - 1) * 50) / 100)];
    stats.p75 = values[static_cast<size_t>(((stats.n - 1) * 75) / 100)];
    stats.iqr = stats.p75 - stats.p25;
    for (i64 value : values) {
        if (2 * value < 2 * stats.p25 - 3 * stats.iqr ||
            2 * value > 2 * stats.p75 + 3 * stats.iqr) {
            stats.outliers += 1;
        }
    }
    return stats;
}

string met_render_report(const vector<Sample> &items, const string &group) {
    Stats stats = met_compute_stats(items);
    ostringstream out;
    out << "OK REPORT group=" << group << " n=" << stats.n << " sum=" << stats.sum
        << " min=" << stats.minimum << " max=" << stats.maximum
        << " mean=" << stats.mean << " median=" << stats.median
        << " p25=" << stats.p25 << " p75=" << stats.p75
        << " iqr=" << stats.iqr << " outliers=" << stats.outliers;
    return out.str();
}

string met_render_filter(const vector<Sample> &items) {
    ostringstream out;
    out << "OK FILTER count=" << items.size();
    for (const Sample &item : items) {
        out << "\nROW id=" << item.id << " group=" << item.group
            << " value=" << item.value << " weight=" << item.weight
            << " score=" << item.score();
    }
    return out.str();
}

string met_render_leaderboard(const vector<Sample> &items) {
    ostringstream out;
    out << "OK LEADERBOARD count=" << items.size();
    size_t position = 1;
    for (const Sample &item : items) {
        out << "\nRANK pos=" << position << " id=" << item.id
            << " score=" << item.score() << " value=" << item.value
            << " weight=" << item.weight;
        position += 1;
    }
    return out.str();
}

}  // namespace engine

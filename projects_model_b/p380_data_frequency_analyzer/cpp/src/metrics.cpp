#include "common.hpp"

using namespace std;
using namespace engine;

Stats engine::met_compute(const Dataset &dataset) {
    vector<i64> values = dataset.values;
    std::sort(values.begin(), values.end());
    const long long n = static_cast<long long>(values.size());
    map<i64, long long> counts;
    long long total = 0;
    for (i64 value : values) {
        total += value;
        counts[value] += 1;
    }
    Stats stats;
    stats.n = n;
    stats.distinct = static_cast<long long>(counts.size());
    stats.sum = total;
    stats.mean100 = dom_trunc_div(total * 100, n);
    if (n % 2 == 1) {
        stats.median100 = values[static_cast<size_t>(n / 2)] * 100;
    } else {
        const i64 pair = values[static_cast<size_t>(n / 2 - 1)] +
                         values[static_cast<size_t>(n / 2)];
        stats.median100 = dom_trunc_div(pair * 100, 2);
    }
    stats.mode = counts.begin()->first;
    long long best = 0;
    for (const auto &entry : counts) {
        if (entry.second > best) {
            best = entry.second;
            stats.mode = entry.first;
        }
    }
    std::pair<i64, i64> extremes = srch_extremes(dataset);
    stats.min = extremes.first;
    stats.max = extremes.second;
    return stats;
}

string engine::met_register(const string &ds_id, const string &label) {
    return "OK REGISTER ds=" + ds_id + " label=" + label;
}

string engine::met_add(const string &ds_id, i64 value, size_t total) {
    return "OK ADD ds=" + ds_id + " value=" + std::to_string(value) +
           " n=" + std::to_string(total);
}

vector<string> engine::met_freq(const Dataset &dataset, const vector<Row> &rows) {
    vector<string> lines;
    lines.push_back("FREQ ds=" + dataset.ds_id +
                    " rows=" + std::to_string(rows.size()));
    for (const Row &row : rows) {
        lines.push_back("ROW value=" + std::to_string(row.value) +
                        " count=" + std::to_string(row.count));
    }
    return lines;
}

vector<string> engine::met_leaderboard(const Dataset &dataset,
                                       const vector<Row> &rows, size_t limit) {
    vector<string> lines;
    lines.push_back("LEADERBOARD ds=" + dataset.ds_id +
                    " k=" + std::to_string(limit));
    const long long total = static_cast<long long>(dataset.values.size());
    size_t rank = 1;
    for (const Row &row : rows) {
        const long long share = dom_trunc_div(row.count * 10000, total);
        lines.push_back("RANK rank=" + std::to_string(rank) +
                        " value=" + std::to_string(row.value) +
                        " count=" + std::to_string(row.count) +
                        " share10000=" + std::to_string(share));
        rank += 1;
    }
    return lines;
}

string engine::met_stats(const Dataset &dataset, const Stats &stats) {
    return "STATS ds=" + dataset.ds_id + " n=" + std::to_string(stats.n) +
           " distinct=" + std::to_string(stats.distinct) +
           " sum=" + std::to_string(stats.sum) +
           " mean100=" + std::to_string(stats.mean100) +
           " median100=" + std::to_string(stats.median100) +
           " mode=" + std::to_string(stats.mode) +
           " min=" + std::to_string(stats.min) +
           " max=" + std::to_string(stats.max);
}

string engine::met_filter(const Dataset &dataset, i64 low, i64 high,
                          const Scan &scan) {
    const long long total = static_cast<long long>(dataset.values.size());
    const long long ratio = dom_trunc_div(scan.inside * 10000, total);
    return "FILTER ds=" + dataset.ds_id + " lo=" + std::to_string(low) +
           " hi=" + std::to_string(high) +
           " in=" + std::to_string(scan.inside) +
           " below=" + std::to_string(scan.below) +
           " above=" + std::to_string(scan.above) +
           " ratio10000=" + std::to_string(ratio);
}

string engine::met_inspect(const Dataset &dataset, long long revision, size_t depth,
                           const string &last_op) {
    return "INSPECT ds=" + dataset.ds_id + " label=" + dataset.label +
           " n=" + std::to_string(dataset.count()) +
           " distinct=" + std::to_string(dataset.distinct()) +
           " created=" + std::to_string(dataset.created) +
           " version=" + std::to_string(revision) +
           " journal=" + std::to_string(depth) + " last=" + last_op;
}

string engine::met_rollback(size_t undone, long long revision) {
    return "ROLLBACK undone=" + std::to_string(undone) +
           " version=" + std::to_string(revision);
}

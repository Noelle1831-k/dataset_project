#include "common.hpp"

using namespace std;

namespace engine {
namespace {

i64 median_of(const vector<i64> &sorted) {
    size_t count = sorted.size();
    if (count == 0) {
        return 0;
    }
    if (count % 2 == 1) {
        return sorted[count / 2];
    }
    i64 left = sorted[count / 2 - 1];
    i64 right = sorted[count / 2];
    return (left + right) / 2;
}

i64 percentile_of(const vector<i64> &sorted, i64 pct) {
    if (sorted.empty()) {
        return 0;
    }
    size_t index = static_cast<size_t>(pct * (static_cast<i64>(sorted.size()) - 1) / 100);
    return sorted[index];
}

}  // namespace

Summary met_summarize(const vector<Expense> &rows) {
    Summary summary{};
    vector<i64> values;
    for (const Expense &rec : rows) {
        values.push_back(rec.cents);
    }
    sort(values.begin(), values.end());
    summary.count = static_cast<i64>(values.size());
    if (values.empty()) {
        return summary;
    }
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    summary.total = total;
    summary.avg = total / summary.count;
    summary.threshold = summary.avg * 2;
    i64 outliers = 0;
    for (i64 value : values) {
        if (value > summary.threshold) {
            outliers += 1;
        }
    }
    summary.outliers = outliers;
    summary.median = median_of(values);
    summary.p90 = percentile_of(values, 90);
    summary.min = values.front();
    summary.max = values.back();
    return summary;
}

vector<string> met_render_report(const Scope &scope, const Summary &summary,
                                const vector<string> &blocks, size_t categories,
                                const Rollup &rollup, i64 basis, i64 projected) {
    string label = scope.has_category ? "category=" + scope.category : "all";
    vector<string> lines;
    lines.push_back("REPORT scope=" + label + " count=" + to_string(summary.count) +
                    " total=" + to_string(summary.total) + " avg=" + to_string(summary.avg) +
                    " median=" + to_string(summary.median) + " p90=" + to_string(summary.p90) +
                    " max=" + to_string(summary.max) + " min=" + to_string(summary.min));
    lines.push_back("ROLLUP spend=" + to_string(rollup.spend) + " budget=" +
                    to_string(rollup.budget) + " remaining=" + to_string(rollup.remaining) +
                    " util=" + to_string(rollup.util));
    for (const string &line : blocks) {
        lines.push_back(line);
    }
    lines.push_back("FORECAST horizon=" + to_string(scope.horizon) + " basis_days=" +
                    to_string(basis) + " projected=" + to_string(projected));
    lines.push_back("OUTLIERS count=" + to_string(summary.outliers) + " threshold=" +
                    to_string(summary.threshold));
    lines.push_back("END categories=" + to_string(categories));
    return lines;
}

vector<string> met_render_leaderboard(const RankResult &ranked, i64 k) {
    vector<string> lines;
    lines.push_back("LEADERBOARD k=" + to_string(k) + " total=" + to_string(ranked.total) +
                    " categories=" + to_string(ranked.categories));
    for (const RankRow &row : ranked.rows) {
        lines.push_back(to_string(row.rank) + " name=" + row.name + " spent=" +
                        to_string(row.cents) + " share=" + to_string(row.share));
    }
    lines.push_back("END");
    return lines;
}

}  // namespace engine

#include "common.hpp"
using namespace std;
using namespace engine;

i64 engine::met_median(const vector<i64>& sorted) {
    const size_t count = sorted.size();
    if (count == 0) return 0;
    const size_t middle = count / 2;
    if (count % 2 == 1) return sorted[middle];
    return (sorted[middle - 1] + sorted[middle]) / 2;
}

i64 engine::met_percentile(const vector<i64>& sorted, int percent) {
    if (sorted.empty()) return 0;
    const size_t index = static_cast<size_t>((percent * static_cast<int>(sorted.size()) + 99) / 100 - 1);
    return sorted[index];
}

vector<string> engine::met_report(const Registry& registry, const Args& args) {
    if (!args.entries.empty()) return {"ERR ARG"};
    const vector<Expression> items = registry.ordered();
    vector<i64> scores;
    i64 total = 0;
    i64 high = 0;
    i64 active = 0;
    vector<string> regions;
    for (const Expression& expr : items) {
        scores.push_back(expr.score);
        total += expr.score;
        if (expr.score >= 9000) ++high;
        if (!expr.archived) ++active;
        if (find(regions.begin(), regions.end(), expr.region) == regions.end()) regions.push_back(expr.region);
    }
    sort(scores.begin(), scores.end());
    const i64 count = static_cast<i64>(items.size());
    const i64 mean = count == 0 ? 0 : total / count;
    vector<Expression> ranked = items;
    sort(ranked.begin(), ranked.end(), [](const Expression& left, const Expression& right) {
        if (left.score != right.score) return left.score > right.score;
        return left.id < right.id;
    });
    const string top = ranked.empty() ? "-" : ranked.front().id;
    ostringstream out;
    out << "REPORT ENTRIES=" << count << " ACTIVE=" << active << " REGIONS=" << regions.size()
        << " HIGH=" << high << " MEAN=" << mean << " MEDIAN=" << met_median(scores)
        << " P90=" << met_percentile(scores, 90) << " TOP=" << top;
    return {out.str()};
}

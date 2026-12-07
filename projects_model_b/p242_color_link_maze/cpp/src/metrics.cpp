#include "common.hpp"

using namespace std;
using namespace engine;

EvalData engine::evaluate(const Registry &registry) {
    vector<vector<int>> groups = registry.components();
    map<int, int> counts = registry.colorCounts();
    int complete = 0;
    int growth = 0;
    for (const vector<int> &group : groups) {
        int size = static_cast<int>(group.size());
        growth += size - 1;
        const Block *first = registry.find(group.front());
        if (size >= 2 && first != nullptr && counts[first->color] == size) complete += 1;
    }
    i64 score = static_cast<i64>(registry.links.size()) * 10 + growth * 5LL + complete * 25LL;
    return EvalData{static_cast<int>(registry.blocks.size()), static_cast<int>(registry.links.size()),
                    static_cast<int>(groups.size()), complete, score};
}

StatsData engine::rollup(const Registry &registry) {
    map<int, int> degrees = registry.degrees();
    vector<int> values;
    int total = 0;
    for (const auto &entry : degrees) {
        values.push_back(entry.second);
        total += entry.second;
    }
    sort(values.begin(), values.end());
    int count = static_cast<int>(values.size());
    int meanBp = count > 0 ? static_cast<int>((static_cast<i64>(total) * 10000) / count) : 0;
    int median = count > 0 ? values[(count - 1) / 2] : 0;
    int outliers = 0;
    for (int value : values) if (static_cast<i64>(value) * 10000 > meanBp * 2LL) outliers += 1;
    return StatsData{count, static_cast<int>(registry.links.size()), total, meanBp, median,
                     count > 0 ? values.back() : 0, static_cast<int>(registry.colorCounts().size()),
                     static_cast<int>(registry.components().size()), outliers};
}

vector<string> engine::renderEval(const EvalData &data) {
    ostringstream out;
    out << "OK EVAL blocks=" << data.blocks << " links=" << data.links << " groups="
        << data.groups << " complete=" << data.complete << " score=" << data.score;
    return {out.str()};
}

vector<string> engine::renderStats(const StatsData &data) {
    ostringstream out;
    out << "OK QUERY STATS blocks=" << data.blocks << " links=" << data.links
        << " degree_sum=" << data.degree_sum << " mean_bp=" << data.mean_bp
        << " median=" << data.median << " max=" << data.maximum
        << " colors=" << data.colors << " groups=" << data.groups
        << " outliers=" << data.outliers;
    return {out.str()};
}

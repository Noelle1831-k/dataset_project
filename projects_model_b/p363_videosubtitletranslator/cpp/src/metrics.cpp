#include "common.hpp"

using namespace std;
using namespace engine;

string engine::render_row(const Project& project) {
    return "ROW id=" + project.pid + " fmt=" + project.fmt +
           " status=" + project.status +
           " cues=" + to_string(project.cues) +
           " chars=" + to_string(project.chars) +
           " cost=" + to_string(project.cost) +
           " coverage=" + to_string(project.coverage);
}

string engine::render_project(const Project& project) {
    return "STAT id=" + project.pid +
           " cues=" + to_string(project.cues) +
           " chars=" + to_string(project.chars) +
           " cost=" + to_string(project.cost) +
           " coverage=" + to_string(project.coverage) +
           " rev=" + to_string(project.rev) +
           " status=" + project.status +
           " segs=" + to_string(project.segs);
}

i64 engine::median_of(vector<i64> values) {
    if (values.empty()) return 0;
    sort(values.begin(), values.end());
    size_t size = values.size();
    if (size % 2 == 1) return values[size / 2];
    return (values[size / 2 - 1] + values[size / 2]) / 2;
}

i64 engine::percentile(vector<i64> values, i64 pct) {
    if (values.empty()) return 0;
    sort(values.begin(), values.end());
    size_t idx = static_cast<size_t>(((static_cast<i64>(values.size()) - 1) * pct) / 100);
    return values[idx];
}

string engine::render_totals(Registry& registry) {
    Totals sum = registry.totals();
    vector<i64> costs;
    for (Project* project : registry.all_sorted()) costs.push_back(project->cost);
    i64 mean = sum.count > 0 ? sum.cost / sum.count : 0;
    i64 outliers = 0;
    for (i64 value : costs) {
        if (sum.count > 0 && value > 2 * mean) outliers += 1;
    }
    return "STAT count=" + to_string(sum.count) +
           " cues=" + to_string(sum.cues) +
           " chars=" + to_string(sum.chars) +
           " cost=" + to_string(sum.cost) +
           " mean=" + to_string(mean) +
           " median=" + to_string(median_of(costs)) +
           " p90=" + to_string(percentile(costs, 90)) +
           " outliers=" + to_string(outliers);
}

#include "common.hpp"
using namespace std;
using namespace engine;
namespace engine {

i64 met_median(vector<i64> values) {
    if (values.empty()) return 0;
    sort(values.begin(), values.end());
    size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) return values[middle];
    return (values[middle - 1] + values[middle]) / 2;
}

i64 met_percentile90(vector<i64> values) {
    if (values.empty()) return 0;
    sort(values.begin(), values.end());
    i64 rank = (90 * static_cast<i64>(values.size()) + 99) / 100;
    return values[static_cast<size_t>(rank - 1)];
}

Summary met_summary(const Registry &registry, i64 revision) {
    vector<i64> values;
    for (const auto &item : registry.issues) values.push_back(dom_weight(item.second.severity));
    Summary summary;
    summary.files = static_cast<i64>(registry.files.size());
    summary.issues = static_cast<i64>(values.size());
    for (i64 value : values) {
        summary.risk += value;
        if (value == 90) summary.critical += 1;
    }
    summary.median = met_median(values);
    summary.p90 = met_percentile90(values);
    summary.rev = revision;
    return summary;
}

string met_render(const Summary &summary) {
    return "REPORT files=" + to_string(summary.files) + " issues=" + to_string(summary.issues) +
           " risk=" + to_string(summary.risk) + " median=" + to_string(summary.median) +
           " p90=" + to_string(summary.p90) + " critical=" + to_string(summary.critical) +
           " rev=" + to_string(summary.rev);
}

string met_inspect(const IssueRec &record) {
    return "ISSUE " + record.id + " file=" + record.file_id + " rule=" + record.rule +
           " severity=" + record.severity + " line=" + to_string(record.line) +
           " weight=" + to_string(dom_weight(record.severity));
}
} // namespace engine

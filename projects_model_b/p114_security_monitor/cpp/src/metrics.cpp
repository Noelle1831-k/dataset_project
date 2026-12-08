#include "common.hpp"

namespace engine {

using namespace std;

string format_node(const Node &node, i64 revision) {
    std::ostringstream out;
    out << "NODE id=" << node.id << " ip=" << node.ip << " zone=" << node.zone
        << " kind=" << node.kind << " risk=" << node.risk << " state=" << node.state
        << " alert=" << severity(node.risk, node.state);
    if (revision >= 0) {
        out << " rev=" << revision;
    }
    return out.str();
}

static i64 median(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

static i64 percentile90(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    size_t index = static_cast<size_t>((90 * static_cast<i64>(values.size()) + 99) / 100 - 1);
    return values[index];
}

string build_report(const vector<Node> &nodes, i64 revision) {
    vector<i64> risks;
    i64 critical = 0;
    i64 high = 0;
    for (const Node &node : nodes) {
        if (node.state == "SUPPRESSED") {
            continue;
        }
        risks.push_back(node.risk);
        if (node.risk >= 900) {
            critical += 1;
        } else if (node.risk >= 750) {
            high += 1;
        }
    }
    std::sort(risks.begin(), risks.end());
    i64 total = 0;
    for (i64 value : risks) {
        total += value;
    }
    i64 mean = risks.empty() ? 0 : total / static_cast<i64>(risks.size());
    i64 low = risks.empty() ? 0 : risks.front();
    i64 high_value = risks.empty() ? 0 : risks.back();
    std::ostringstream out;
    out << "REPORT nodes=" << nodes.size() << " active=" << risks.size()
        << " suppressed=" << nodes.size() - risks.size() << " critical=" << critical
        << " high=" << high << " mean=" << mean << " median=" << median(risks)
        << " p90=" << percentile90(risks) << " min=" << low << " max=" << high_value
        << " rev=" << revision;
    return out.str();
}

} // namespace engine

#include "common.hpp"

using namespace std;

namespace engine {

i64 computeScore(const Workspace& workspace) {
    const i64 coverage = coverageBp(workspace);
    const i64 base = (coverage * 70) / 10000;
    i64 bonus = workspace.priority * 4;
    if (workspace.status == STATUS_MERGED) {
        bonus += 10;
    }
    const i64 raw = base + bonus - workspace.conflicts * 6;
    if (raw < 0) {
        return 0;
    }
    if (raw > 100) {
        return 100;
    }
    return raw;
}

i64 meanScore(const vector<Workspace>& items) {
    if (items.empty()) {
        return 0;
    }
    i64 total = 0;
    for (const Workspace& workspace : items) {
        total += computeScore(workspace);
    }
    return total / static_cast<i64>(items.size());
}

i64 medianLines(const vector<Workspace>& items) {
    if (items.empty()) {
        return 0;
    }
    vector<i64> ordered;
    ordered.reserve(items.size());
    for (const Workspace& workspace : items) {
        ordered.push_back(workspace.lines);
    }
    sort(ordered.begin(), ordered.end());
    const size_t middle = (ordered.size() - 1) / 2;
    if (ordered.size() % 2 == 1) {
        return ordered[middle];
    }
    return (ordered[middle] + ordered[middle + 1]) / 2;
}

i64 percentileScore(const vector<Workspace>& items, i64 percent) {
    if (items.empty()) {
        return 0;
    }
    vector<i64> ordered;
    ordered.reserve(items.size());
    for (const Workspace& workspace : items) {
        ordered.push_back(computeScore(workspace));
    }
    sort(ordered.begin(), ordered.end());
    const size_t index = static_cast<size_t>((static_cast<i64>(ordered.size()) - 1) * percent / 100);
    return ordered[index];
}

string formatDetail(const Workspace& workspace) {
    return "DETAIL id=" + workspace.eid +
           " owner=" + workspace.owner +
           " lines=" + to_string(workspace.lines) +
           " reviewed=" + to_string(workspace.reviewed) +
           " coverage_bp=" + to_string(coverageBp(workspace)) +
           " conflicts=" + to_string(workspace.conflicts) +
           " priority=" + to_string(workspace.priority) +
           " status=" + workspace.status +
           " rev=" + to_string(workspace.rev) +
           " score=" + to_string(computeScore(workspace));
}

string formatResult(const vector<Workspace>& items) {
    return "RESULT count=" + to_string(items.size()) +
           " mean=" + to_string(meanScore(items)) +
           " max=" + to_string(percentileScore(items, 100)) +
           " p90=" + to_string(percentileScore(items, 90)) +
           " median_lines=" + to_string(medianLines(items));
}

string formatRow(size_t rank, const Workspace& workspace) {
    return "ROW rank=" + to_string(rank) +
           " id=" + workspace.eid +
           " score=" + to_string(computeScore(workspace)) +
           " lines=" + to_string(workspace.lines) +
           " status=" + workspace.status;
}

}  // namespace engine

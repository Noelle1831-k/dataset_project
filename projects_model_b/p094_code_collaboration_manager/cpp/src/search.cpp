#include "common.hpp"

using namespace std;

namespace engine {

bool resolveStatus(const string& raw, string& out) {
    string upper = raw;
    for (size_t index = 0; index < upper.size(); ++index) {
        upper[index] = static_cast<char>(toupper(static_cast<unsigned char>(upper[index])));
    }
    if (upper == "ALL") {
        out = "";
        return true;
    }
    if (upper == STATUS_OPEN || upper == STATUS_REVIEW || upper == STATUS_MERGED) {
        out = upper;
        return true;
    }
    return false;
}

vector<string> runFilter(const Registry& registry, i64 minScore,
                         const string& statusFilter, i64 limit) {
    vector<Workspace> selected;
    for (const Workspace& workspace : registry.all()) {
        if (computeScore(workspace) < minScore) {
            continue;
        }
        if (!statusFilter.empty() && workspace.status != statusFilter) {
            continue;
        }
        selected.push_back(workspace);
    }
    sort(selected.begin(), selected.end(), [](const Workspace& left, const Workspace& right) {
        const i64 leftScore = computeScore(left);
        const i64 rightScore = computeScore(right);
        if (leftScore != rightScore) {
            return leftScore > rightScore;
        }
        return left.eid < right.eid;
    });
    if (limit >= 0 && static_cast<size_t>(limit) < selected.size()) {
        selected.resize(static_cast<size_t>(limit));
    }
    vector<string> lines;
    lines.push_back(formatResult(selected));
    for (size_t index = 0; index < selected.size(); ++index) {
        lines.push_back(formatRow(index + 1, selected[index]));
    }
    return lines;
}

}  // namespace engine

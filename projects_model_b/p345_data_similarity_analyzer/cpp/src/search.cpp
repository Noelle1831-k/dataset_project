#include "common.hpp"
using namespace std;
namespace engine {
Status Compare(const Registry& registry, const string& left, const string& right,
               const string& metric, i64& score) {
    const Dataset* leftData = registry.Find(left);
    const Dataset* rightData = registry.Find(right);
    if (leftData == nullptr || rightData == nullptr) {
        return Status::NotFound;
    }
    score = Similarity(*leftData, *rightData, metric);
    return Status::Ok;
}
Status RankedRows(const Registry& registry, const string& target, const string& metric,
                  i64 low, i64 high, int limit, vector<ScoreRow>& rows) {
    const Dataset* targetData = registry.Find(target);
    if (targetData == nullptr) {
        return Status::NotFound;
    }
    for (const string& name : registry.Ids()) {
        if (name == target) {
            continue;
        }
        const Dataset* other = registry.Find(name);
        i64 score = Similarity(*targetData, *other, metric);
        if (low <= score && score <= high) {
            rows.push_back(ScoreRow{name, score});
        }
    }
    sort(rows.begin(), rows.end(), [](const ScoreRow& a, const ScoreRow& b) {
        if (a.score != b.score) {
            return a.score > b.score;
        }
        return a.name < b.name;
    });
    if (limit >= 0 && static_cast<int>(rows.size()) > limit) {
        rows.resize(static_cast<size_t>(limit));
    }
    return Status::Ok;
}
void BuildMatrix(const Registry& registry, const string& metric,
                 vector<string>& ids, vector<MatrixRow>& rows) {
    ids = registry.Ids();
    for (const string& leftName : ids) {
        const Dataset* left = registry.Find(leftName);
        MatrixRow row{leftName, {}};
        for (const string& rightName : ids) {
            const Dataset* right = registry.Find(rightName);
            row.scores.push_back(Similarity(*left, *right, metric));
        }
        rows.push_back(row);
    }
}
}

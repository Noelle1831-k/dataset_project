#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
bool known_grade(const string& grade) {
    return grade == "EASY" || grade == "NORMAL" || grade == "HARD" || grade == "EPIC";
}
}  // namespace

vector<Quest> engine::select_quests(const Registry& registry, const vector<Field>& fields) {
    require_keys(fields, {"tier", "min_score", "max_score", "grade"});
    const auto tier = optional_int(fields, "tier", 1, 5);
    const auto minimum = optional_int(fields, "min_score", 0, 9999);
    const auto maximum = optional_int(fields, "max_score", 0, 9999);
    const string* grade = find_value(fields, "grade");
    if (grade != nullptr && !known_grade(*grade)) throw EngineError(Status::BadArg);
    if (minimum && maximum && *minimum > *maximum) throw EngineError(Status::BadArg);

    vector<Quest> matches;
    for (const Quest& quest : registry.all()) {
        if (tier && quest.tier != *tier) continue;
        if (minimum && quest.score < *minimum) continue;
        if (maximum && quest.score > *maximum) continue;
        if (grade != nullptr && quest.grade != *grade) continue;
        matches.push_back(quest);
    }
    sort(matches.begin(), matches.end(), [](const Quest& left, const Quest& right) {
        if (left.score != right.score) return left.score > right.score;
        return left.qid < right.qid;
    });
    return matches;
}

OperationResult engine::render_filter(const Registry& registry, const vector<Field>& fields) {
    const vector<Quest> matches = select_quests(registry, fields);
    OperationResult result;
    result.lines.push_back("OK FILTER count=" + to_string(matches.size()));
    for (const Quest& quest : matches) {
        result.lines.push_back("QUEST id=" + quest.qid + " score=" + to_string(quest.score) +
                               " grade=" + quest.grade + " tier=" + to_string(quest.tier));
    }
    return result;
}

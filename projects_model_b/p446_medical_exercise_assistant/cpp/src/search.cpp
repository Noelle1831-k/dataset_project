#include "common.hpp"
using namespace std;
using namespace engine;

vector<string> engine::handle_filter(const Registry& registry, const Args& args) {
    string bad = check_keys(args, {"condition", "max_level", "max_impact", "sort",
        "limit"}, {"condition"});
    if (!bad.empty()) return {bad};
    TextArg condition = read_text(args, "condition", true);
    IntArg max_level = read_int(args, "max_level", false, 5, 1, 5);
    IntArg max_impact = read_int(args, "max_impact", false, 100, 0, 100);
    IntArg limit = read_int(args, "limit", false, 100, 1, 100);
    TextArg sort_arg = read_text(args, "sort", false);
    if (!condition.ok || !max_level.ok || !max_impact.ok || !limit.ok ||
            !sort_arg.ok) {
        if (!condition.ok) return {condition.error};
        if (!max_level.ok) return {max_level.error};
        if (!max_impact.ok) return {max_impact.error};
        if (!limit.ok) return {limit.error};
        return {sort_arg.error};
    }
    string sort_key = sort_arg.present ? sort_arg.value : "id";
    if (sort_key != "id" && sort_key != "level" && sort_key != "impact") {
        return {"ERR ARG"};
    }
    vector<Exercise> selected;
    for (const Exercise& item : registry.all_exercises()) {
        if (item.condition != condition.value) continue;
        if (item.level > max_level.value || item.impact > max_impact.value) continue;
        selected.push_back(item);
    }
    if (sort_key == "level") {
        sort(selected.begin(), selected.end(), [](const Exercise& left,
                const Exercise& right) {
            if (left.level != right.level) return left.level < right.level;
            return left.ex_id < right.ex_id;
        });
    } else if (sort_key == "impact") {
        sort(selected.begin(), selected.end(), [](const Exercise& left,
                const Exercise& right) {
            if (left.impact != right.impact) return left.impact < right.impact;
            return left.ex_id < right.ex_id;
        });
    } else {
        sort(selected.begin(), selected.end(), [](const Exercise& left,
                const Exercise& right) { return left.ex_id < right.ex_id; });
    }
    size_t emitted = min(selected.size(), static_cast<size_t>(limit.value));
    vector<string> lines;
    for (size_t index = 0; index < emitted; ++index) {
        const Exercise& item = selected[index];
        lines.push_back("EX id=" + item.ex_id + " name=" + item.name +
            " condition=" + item.condition + " level=" + to_string(item.level) +
            " reps=" + to_string(item.reps) + " hold=" + to_string(item.hold) +
            " impact=" + to_string(item.impact));
    }
    lines.push_back("COUNT " + to_string(emitted));
    return lines;
}

vector<string> engine::handle_leaderboard(const Registry& registry,
        const Args& args) {
    string bad = check_keys(args, {"k", "condition"}, {});
    if (!bad.empty()) return {bad};
    IntArg k = read_int(args, "k", false, 5, 1, 20);
    TextArg condition = read_text(args, "condition", false);
    if (!k.ok || !condition.ok) return {k.ok ? condition.error : k.error};
    vector<pair<string, Stats>> candidates;
    for (const Enrollment& plan : registry.all_plans()) {
        const Exercise* exercise = registry.get_exercise(plan.ex_id);
        if (exercise == nullptr) continue;
        if (condition.present && exercise->condition != condition.value) continue;
        Stats stats = summarize(registry, plan.patient);
        if (!stats.found || stats.empty) continue;
        candidates.push_back(make_pair(plan.patient, stats));
    }
    sort(candidates.begin(), candidates.end(),
        [](const pair<string, Stats>& left, const pair<string, Stats>& right) {
            if (left.second.score != right.second.score) {
                return left.second.score > right.second.score;
            }
            if (left.second.adherence != right.second.adherence) {
                return left.second.adherence > right.second.adherence;
            }
            return left.first < right.first;
        });
    size_t emitted = min(candidates.size(), static_cast<size_t>(k.value));
    if (emitted == 0) return {"ERR EMPTY"};
    vector<string> lines;
    for (size_t index = 0; index < emitted; ++index) {
        lines.push_back(format_rank(index + 1, candidates[index].first,
            candidates[index].second));
    }
    return lines;
}

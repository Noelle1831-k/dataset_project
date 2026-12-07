#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
bool primary_less(Run *left, Run *right, const string &field, bool ascending) {
    if (field == "status") {
        if (left->status == right->status) return false;
        bool less = left->status < right->status;
        return ascending ? less : !less;
    }
    i64 a = left->id;
    i64 b = right->id;
    if (field == "score") {
        a = left->score;
        b = right->score;
    } else if (field == "level") {
        a = left->level;
        b = right->level;
    } else if (field == "lines") {
        a = left->lines;
        b = right->lines;
    }
    if (a == b) return false;
    return ascending ? a < b : a > b;
}

} // namespace

vector<string> engine::query_runs(Registry &registry, const Args &args) {
    ensure_keys(args, {"level", "status", "min_score", "sort", "order", "limit"});
    auto level = optional_int(args, "level", 1, 5);
    auto status = optional_enum(args, "status", {"active", "complete", "stuck", "abandoned"});
    auto min_score = optional_int(args, "min_score", 0);
    string sort = optional_enum(args, "sort", {"id", "score", "level", "lines", "status"})
                      .value_or("id");
    string order = optional_enum(args, "order", {"asc", "desc"}).value_or("asc");
    i64 limit = optional_int(args, "limit", 1, 50).value_or(50);
    vector<Run *> selected;
    for (Run *run : registry.ordered()) {
        if (level.has_value() && run->level != *level) continue;
        if (status.has_value() && run->status != *status) continue;
        if (min_score.has_value() && run->score < *min_score) continue;
        selected.push_back(run);
    }
    stable_sort(selected.begin(), selected.end(), [](Run *a, Run *b) {
        return a->id < b->id;
    });
    stable_sort(selected.begin(), selected.end(), [&](Run *a, Run *b) {
        return primary_less(a, b, sort, order == "asc");
    });
    vector<string> lines;
    size_t shown = min(selected.size(), static_cast<size_t>(limit));
    for (size_t i = 0; i < shown; ++i) {
        Run *run = selected[i];
        ostringstream out;
        out << "RUN id=" << run->id << " level=" << run->level
            << " status=" << run->status << " score=" << run->score
            << " lines=" << run->lines << " moves=" << run->moves
            << " target=" << run->target;
        lines.push_back(out.str());
    }
    ostringstream end;
    end << "END count=" << shown << " total=" << registry.total();
    lines.push_back(end.str());
    return lines;
}

vector<Run *> engine::leaderboard(Registry &registry, optional<i64> level, i64 limit) {
    vector<Run *> candidates;
    for (Run *run : registry.ordered()) {
        if (level.has_value() && run->level != *level) continue;
        if (run->status == "active") continue;
        candidates.push_back(run);
    }
    stable_sort(candidates.begin(), candidates.end(), [](Run *a, Run *b) {
        if (a->score != b->score) return a->score > b->score;
        if (a->lines != b->lines) return a->lines > b->lines;
        return a->id < b->id;
    });
    size_t shown = min(candidates.size(), static_cast<size_t>(limit));
    candidates.resize(shown);
    return candidates;
}

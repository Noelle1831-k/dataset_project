#include "common.hpp"
using namespace std;
using namespace engine;

static bool id_less(const Skill &left, const Skill &right) {
    return left.sid < right.sid;
}

void engine::filter_records(const vector<Skill> &records, const FilterSpec &spec, vector<Skill> &out) {
    out.clear();
    for (const Skill &record : records) {
        if (spec.sport.has_value() && record.sport != spec.sport.value()) continue;
        if (spec.level.has_value() && record.level != spec.level.value()) continue;
        if (spec.minimum.has_value() && mastery_bp(record) < spec.minimum.value()) continue;
        out.push_back(record);
    }
    if (spec.order == "id") {
        sort(out.begin(), out.end(), id_less);
    } else if (spec.order == "reps") {
        sort(out.begin(), out.end(), [](const Skill &left, const Skill &right) {
            if (left.reps != right.reps) return left.reps > right.reps;
            return id_less(left, right);
        });
    } else {
        sort(out.begin(), out.end(), [](const Skill &left, const Skill &right) {
            i64 lm = mastery_bp(left);
            i64 rm = mastery_bp(right);
            if (lm != rm) return lm > rm;
            return id_less(left, right);
        });
    }
}

void engine::leaderboard_records(const vector<Skill> &records, i64 limit, vector<Skill> &out) {
    out = records;
    sort(out.begin(), out.end(), [](const Skill &left, const Skill &right) {
        i64 lm = mastery_bp(left), rm = mastery_bp(right);
        if (lm != rm) return lm > rm;
        if (left.best != right.best) return left.best > right.best;
        if (left.reps != right.reps) return left.reps > right.reps;
        return id_less(left, right);
    });
    if (static_cast<i64>(out.size()) > limit) out.resize(static_cast<size_t>(limit));
}

vector<string> engine::render_filtered(const vector<Skill> &records, const FilterSpec &spec) {
    vector<Skill> rows;
    filter_records(records, spec, rows);
    return render_filter(rows);
}

vector<string> engine::render_leaderboard(const vector<Skill> &records, i64 limit) {
    vector<Skill> rows;
    leaderboard_records(records, limit, rows);
    return render_board(rows);
}

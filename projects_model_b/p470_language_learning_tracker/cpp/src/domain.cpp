#include "common.hpp"
using namespace std;
using namespace engine;

i64 engine::progress_bps(const Learner &learner) {
    if (learner.target <= 0) {
        return 10000;
    }
    i64 value = learner.minutes * 10000 / learner.target;
    return min<i64>(10000, value);
}

i64 engine::mastery_bps(const Learner &learner) {
    i64 raw = (learner.vocab * 30 + learner.grammar * 50 + learner.minutes * 8) / 10;
    return min<i64>(10000, raw);
}

bool engine::valid_status(const string &value) {
    return value == "active" || value == "paused";
}

string engine::alert_for(const Learner &learner) {
    if (learner.status == "paused") {
        return "paused";
    }
    i64 progress = progress_bps(learner);
    if (progress >= 10000) {
        return "complete";
    }
    if (progress < 5000) {
        return "behind";
    }
    return "ontrack";
}

string engine::crossing_alert(const Learner &before, const Learner &after) {
    i64 old_progress = progress_bps(before);
    i64 new_progress = progress_bps(after);
    if (new_progress >= 10000 && old_progress < 10000) {
        return "GOAL_MET";
    }
    if (new_progress >= 5000 && old_progress < 5000) {
        return "GOAL_HALF";
    }
    return "";
}

#include "common.hpp"

using namespace std;

namespace engine {
namespace {
struct Stats {
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 low = 0;
    i64 high = 0;
};

Stats calculate(vector<i64> values) {
    Stats stats;
    if (values.empty()) return stats;
    sort(values.begin(), values.end());
    const size_t size = values.size();
    i64 total = 0;
    for (i64 value : values) total += value;
    stats.mean = total / static_cast<i64>(size);
    if (size % 2 == 1) {
        stats.median = values[size / 2];
    } else {
        stats.median = (values[size / 2 - 1] + values[size / 2]) / 2;
    }
    const i64 rank = (90 * static_cast<i64>(size) + 99) / 100 - 1;
    stats.p90 = values[static_cast<size_t>(rank)];
    stats.low = values.front();
    stats.high = values.back();
    return stats;
}
} // namespace

vector<string> report_user(const Registry &registry, const Args &args) {
    for (const auto &item : args) {
        if (item.first != "user") return {"ERR FIELD"};
    }
    if (!args.count("user")) return {"ERR VALUE"};
    if (!valid_id(args.at("user"))) return {"ERR VALUE"};
    const User *user = registry.get(args.at("user"));
    if (user == nullptr) return {"ERR NOT_FOUND"};
    vector<i64> loads;
    string plan_id = "none";
    string state = "NONE";
    if (user->plan.exists) {
        for (const Session &session : user->plan.sessions) loads.push_back(session.load);
        plan_id = user->plan.plan_id;
        state = user->plan.revision == user->revision ? "ACTIVE" : "STALE";
    }
    const Stats stats = calculate(loads);
    const i64 total_load = user->plan.exists ? user->plan.total_load : 0;
    const i64 score = total_load * user->adherence / 100;
    vector<string> lines;
    lines.push_back("OK REPORT " + user->user_id);
    lines.push_back("PROFILE id=" + user->user_id + " level=" + to_string(user->level) +
                    " goal=" + user->goal + " days=" + to_string(user->days) +
                    " minutes=" + to_string(user->minutes) + " equipment=" +
                    user->equipment + " adherence=" + to_string(user->adherence));
    lines.push_back("PLAN " + plan_id + " sessions=" + to_string(loads.size()) +
                    " rest=" + to_string(7 - user->days) + " weekly=" +
                    to_string(user->plan.exists ? user->plan.weekly_minutes : 0) +
                    " load=" + to_string(total_load) + " state=" + state);
    lines.push_back("LOAD mean=" + to_string(stats.mean) + " median=" +
                    to_string(stats.median) + " p90=" + to_string(stats.p90) +
                    " min=" + to_string(stats.low) + " max=" + to_string(stats.high));
    lines.push_back("SCORE value=" + to_string(score));
    lines.push_back("PROGRESS user=" + to_string(user->revision) + " plan=" +
                    to_string(user->plan.exists ? user->plan.revision : 0));
    if (!user->plan.exists) {
        lines.push_back("ALERT NO_PLAN");
    } else if (state == "STALE") {
        lines.push_back("ALERT PLAN_STALE");
    }
    if (user->adherence < 40) lines.push_back("ALERT LOW_ADHERENCE");
    if (total_load >= 150) lines.push_back("ALERT HIGH_LOAD");
    return lines;
}
} // namespace engine

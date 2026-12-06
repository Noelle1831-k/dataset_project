#include "app.hpp"

namespace fh {

std::map<std::string, int> latest_map(Store &st, const std::string &mid) {
    std::map<std::string, int> result;
    for (const Vital &rec : st.vitals) {
        if (rec.mid == mid) {
            result[rec.kind] = rec.value;
        }
    }
    return result;
}

std::vector<Goal *> goals_for(Store &st, const std::string &mid) {
    std::vector<Goal *> result;
    const std::string kinds[4] = {"DIA", "H", "SYS", "W"};
    for (int i = 0; i < 4; ++i) {
        Goal *goal = find_goal(st, mid, kinds[i]);
        if (goal != nullptr) {
            result.push_back(goal);
        }
    }
    return result;
}

EventStats event_stats(const std::vector<Event *> &events) {
    EventStats stats;
    stats.total = static_cast<int>(events.size());
    for (Event *ev : events) {
        if (ev->done) {
            stats.done += 1;
        } else if (stats.next == nullptr) {
            stats.next = ev;
        }
    }
    stats.open = stats.total - stats.done;
    return stats;
}

std::string bp_category(const std::map<std::string, int> &latest) {
    auto sys = latest.find("SYS");
    auto dia = latest.find("DIA");
    if (sys == latest.end() || dia == latest.end()) {
        return "NA";
    }
    if (sys->second < 120 && dia->second < 80) {
        return "NORMAL";
    }
    if (sys->second < 130 && dia->second < 80) {
        return "ELEVATED";
    }
    return "HYPERTENSION";
}

std::string goal_state(const std::string &kind, bool has_latest, int latest, int target) {
    if (!has_latest) {
        return "NODATA";
    }
    if (kind == "H") {
        return latest >= target ? "MET" : "PENDING";
    }
    return latest <= target ? "MET" : "PENDING";
}

std::vector<std::pair<std::string, int>> metric_candidates(Store &st,
                                                           const std::string &kind) {
    std::vector<std::pair<std::string, int>> result;
    std::vector<Member *> members = members_sorted(st);
    for (Member *member : members) {
        int latest = 0;
        if (latest_vital(st, member->id, kind, latest)) {
            result.push_back(std::make_pair(member->id, latest));
        }
    }
    return result;
}

GoalCounts goal_counts(Store &st) {
    GoalCounts counts;
    for (const auto &pair : st.goals) {
        const Goal &goal = pair.second;
        int latest = 0;
        bool has_latest = latest_vital(st, goal.mid, goal.kind, latest);
        std::string state = goal_state(goal.kind, has_latest, latest, goal.target);
        counts.total += 1;
        if (state == "MET") {
            counts.met += 1;
        } else if (state == "PENDING") {
            counts.pending += 1;
        } else {
            counts.nodata += 1;
        }
    }
    return counts;
}

BpCounts bp_counts(Store &st) {
    BpCounts counts;
    std::vector<Member *> members = members_sorted(st);
    for (Member *member : members) {
        std::map<std::string, int> latest = latest_map(st, member->id);
        std::string category = bp_category(latest);
        if (category == "NORMAL") {
            counts.normal += 1;
        } else if (category == "ELEVATED") {
            counts.elevated += 1;
        } else if (category == "HYPERTENSION") {
            counts.hypertension += 1;
        } else {
            counts.na += 1;
        }
    }
    return counts;
}

EventStats event_totals(Store &st) {
    std::vector<Event *> events = all_events_sorted(st);
    return event_stats(events);
}

}  // namespace fh

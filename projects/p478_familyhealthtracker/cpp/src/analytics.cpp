#include "app.hpp"

namespace fh {

static std::string optional_value(bool present, int value) {
    if (!present) {
        return "NA";
    }
    return std::to_string(value);
}

int bmi_value(bool has_weight, int weight, bool has_height, int height) {
    if (!has_weight || !has_height || height <= 0) {
        return -1;
    }
    return weight * 100000 / (height * height);
}

std::vector<std::string> report_member(Store &st, const std::string &mid) {
    Member *member = find_member(st, mid);
    if (member == nullptr) {
        return std::vector<std::string>{"ERR E_NOENT"};
    }
    std::map<std::string, int> latest = latest_map(st, mid);
    std::vector<std::string> lines;
    lines.push_back("MEMBER " + mid + " " + member->name + " " +
                    std::to_string(member->age));
    auto w = latest.find("W");
    auto h = latest.find("H");
    auto sys = latest.find("SYS");
    auto dia = latest.find("DIA");
    lines.push_back("VITALS W " + optional_value(w != latest.end(), w != latest.end() ? w->second : 0) +
                    " H " + optional_value(h != latest.end(), h != latest.end() ? h->second : 0) +
                    " SYS " + optional_value(sys != latest.end(), sys != latest.end() ? sys->second : 0) +
                    " DIA " + optional_value(dia != latest.end(), dia != latest.end() ? dia->second : 0));
    int bmi = bmi_value(w != latest.end(), w != latest.end() ? w->second : 0,
                        h != latest.end(), h != latest.end() ? h->second : 0);
    lines.push_back("BMI " + std::string(bmi < 0 ? "NA" : std::to_string(bmi)));
    lines.push_back("BP " + bp_category(latest));
    std::vector<Goal *> goals = goals_for(st, mid);
    lines.push_back("GOALS " + std::to_string(goals.size()));
    for (Goal *goal : goals) {
        auto found = latest.find(goal->kind);
        bool has_latest = found != latest.end();
        std::string state = goal_state(goal->kind, has_latest,
                                       has_latest ? found->second : 0, goal->target);
        lines.push_back("GOAL " + goal->kind + " " + std::to_string(goal->target) +
                        " " + std::to_string(goal->deadline) + " " + state);
    }
    std::vector<Event *> events = events_for_member(st, mid);
    EventStats stats = event_stats(events);
    lines.push_back("EVENTS " + std::to_string(stats.total) + " " +
                    std::to_string(stats.done) + " " + std::to_string(stats.open));
    if (stats.next == nullptr) {
        lines.push_back("NEXT NONE");
    } else {
        lines.push_back("NEXT " + stats.next->eid + " " +
                        std::to_string(stats.next->day) + " " + stats.next->type);
    }
    return lines;
}

std::vector<std::string> report_all(Store &st) {
    std::vector<Member *> members = members_sorted(st);
    int total_age = 0;
    for (Member *member : members) {
        total_age += member->age;
    }
    int average = 0;
    if (!members.empty()) {
        average = total_age / static_cast<int>(members.size());
    }
    GoalCounts goals = goal_counts(st);
    EventStats events = event_totals(st);
    int completion = 0;
    if (events.total > 0) {
        completion = events.done * 100 / events.total;
    }
    BpCounts bp = bp_counts(st);
    std::vector<std::string> lines;
    lines.push_back("MEMBERS " + std::to_string(members.size()));
    lines.push_back("AVG_AGE " + std::to_string(average));
    lines.push_back("VITALS " + std::to_string(vital_count(st)));
    lines.push_back("GOALS " + std::to_string(goals.total) + " " +
                    std::to_string(goals.met) + " " + std::to_string(goals.pending) +
                    " " + std::to_string(goals.nodata));
    lines.push_back("EVENTS " + std::to_string(events.total) + " " +
                    std::to_string(events.done) + " " + std::to_string(events.open));
    lines.push_back("COMPLETION " + std::to_string(completion));
    lines.push_back("BP NORMAL " + std::to_string(bp.normal));
    lines.push_back("BP ELEVATED " + std::to_string(bp.elevated));
    lines.push_back("BP HYPERTENSION " + std::to_string(bp.hypertension));
    lines.push_back("BP NA " + std::to_string(bp.na));
    return lines;
}

}  // namespace fh

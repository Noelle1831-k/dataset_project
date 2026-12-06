#include "app.hpp"

#include <string>

std::string cmd_init(PlannerState &state, History &history,
                     const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return "ERR ARGS";
    }
    int level = 0;
    int xp = 0;
    int points = 0;
    if (!parse_int(args[0], 1, 100, &level) ||
        !parse_int(args[1], 0, 1000000000, &xp) ||
        !parse_int(args[2], 0, 1000000000, &points)) {
        return "ERR ARG";
    }
    state.reset(level, xp, points);
    history.clear();
    return "OK INIT " + std::to_string(level) + " " + std::to_string(xp) +
           " " + std::to_string(points);
}

std::string cmd_add(PlannerState &state, History &history,
                    const std::vector<std::string> &args) {
    if (args.size() != 6) {
        return "ERR ARGS";
    }
    int id = 0;
    int cost = 0;
    int power = 0;
    int tier = 0;
    int req_level = 0;
    if (!parse_int(args[0], 1, 1000000, &id) ||
        !parse_int(args[2], 1, 100000, &cost) ||
        !parse_int(args[3], 0, 100000, &power)) {
        return "ERR ARG";
    }
    if (!parse_int(args[4], 1, 5, &tier) ||
        !parse_int(args[5], 1, 100, &req_level)) {
        return "ERR ARG";
    }
    std::string name;
    if (!parse_name(args[1], &name)) {
        return "ERR NAME";
    }
    if (state.find(id) != nullptr) {
        return "ERR DUP";
    }
    if (static_cast<int>(state.skills.size()) >= kMaxSkills) {
        return "ERR FULL";
    }
    history.record(state, "ADD");
    state.add(Skill(id, name, cost, power, tier, req_level));
    return "OK ADD " + std::to_string(id);
}

std::string cmd_plan(PlannerState &state, History &history,
                     const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return "ERR ARGS";
    }
    int id = 0;
    int target = 0;
    if (!parse_int(args[0], 1, 1000000, &id) ||
        !parse_int(args[1], 0, kMaxRank, &target)) {
        return "ERR ARG";
    }
    Skill *skill = state.find(id);
    if (skill == nullptr) {
        return "ERR ID";
    }
    if (target == skill->rank) {
        return "OK PLAN " + std::to_string(id) + " " +
               std::to_string(target) + " " +
               std::to_string(state.skill_points);
    }
    if (target > skill->rank) {
        if (state.level < skill->req_level) {
            return "ERR LEVEL";
        }
        int charge = (target - skill->rank) * skill->cost;
        if (charge > state.skill_points) {
            return "ERR POINTS";
        }
        history.record(state, "PLAN");
        state.skill_points -= charge;
    } else {
        int refund = (skill->rank - target) * skill->cost;
        history.record(state, "PLAN");
        state.skill_points += refund;
    }
    skill->rank = target;
    return "OK PLAN " + std::to_string(id) + " " + std::to_string(target) +
           " " + std::to_string(state.skill_points);
}

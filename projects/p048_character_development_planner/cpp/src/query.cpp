#include "app.hpp"

#include <algorithm>
#include <string>
#include <vector>

static bool matches(const Skill *skill, int tier, int max_cost) {
    if (tier != 0 && skill->tier != tier) {
        return false;
    }
    return skill->cost <= max_cost;
}

static void append_row(std::string *text, const Skill *skill) {
    *text += "SKILL " + std::to_string(skill->id) + " " + skill->name + " ";
    *text += std::to_string(skill->rank) + " " + std::to_string(skill->cost);
    *text += " " + std::to_string(skill->power) + " " +
             std::to_string(skill->tier);
    *text += " " + std::to_string(skill->req_level) + " " +
             std::to_string(skill->score()) + "\n";
}

std::string cmd_list(const PlannerState &state,
                     const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return "ERR ARGS";
    }
    int tier = 0;
    int max_cost = 0;
    if (!parse_int(args[0], 0, 5, &tier) ||
        !parse_int(args[1], 0, 100000, &max_cost)) {
        return "ERR ARG";
    }
    std::vector<const Skill *> rows;
    for (const Skill &skill : state.skills) {
        if (matches(&skill, tier, max_cost)) {
            rows.push_back(&skill);
        }
    }
    std::sort(rows.begin(), rows.end(),
              [](const Skill *left, const Skill *right) {
                  return left->id < right->id;
              });
    std::string text = "LIST " + std::to_string(rows.size()) + "\n";
    for (const Skill *skill : rows) {
        append_row(&text, skill);
    }
    if (!text.empty() && text.back() == '\n') {
        text.pop_back();
    }
    return text;
}

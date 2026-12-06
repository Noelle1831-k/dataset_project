#include "app.hpp"

#include <algorithm>
#include <string>
#include <vector>

std::vector<const Skill *> top_skills(const PlannerState &state, int limit) {
    std::vector<const Skill *> learned = state.learned();
    std::sort(learned.begin(), learned.end(),
              [](const Skill *left, const Skill *right) {
                  int left_score = left->score();
                  int right_score = right->score();
                  if (left_score != right_score) {
                      return left_score > right_score;
                  }
                  return left->id < right->id;
              });
    if (limit < static_cast<int>(learned.size())) {
        learned.resize(static_cast<std::size_t>(limit));
    }
    return learned;
}

std::string cmd_top(const PlannerState &state,
                    const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR ARGS";
    }
    int limit = 0;
    if (!parse_int(args[0], 0, 200, &limit)) {
        return "ERR ARG";
    }
    std::vector<const Skill *> rows = top_skills(state, limit);
    std::string text = "TOP " + std::to_string(rows.size()) + "\n";
    for (std::size_t index = 0; index < rows.size(); index += 1) {
        const Skill *skill = rows[index];
        text += "RANK " + std::to_string(index + 1) + " " +
                std::to_string(skill->id) + " " + skill->name + " " +
                std::to_string(skill->rank) + " " +
                std::to_string(skill->score()) + "\n";
    }
    if (!text.empty() && text.back() == '\n') {
        text.pop_back();
    }
    return text;
}

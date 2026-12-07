#include "common.hpp"

namespace engine {

const std::vector<std::string> &skills() {
    static const std::vector<std::string> values = {
        "communication", "empathy", "listening", "teamwork"
    };
    return values;
}

User createUser(const std::string &uid, const std::string &name, const std::string &focus) {
    User user;
    user.uid = uid;
    user.name = name;
    user.focus = focus;
    for (const auto &skill : skills()) {
        user.points[skill] = 0;
        user.goals[skill] = DEFAULT_GOAL;
    }
    return user;
}

User cloneUser(const User &user) {
    User copy = user;
    return copy;
}

i64 skillPct(i64 points, i64 goal) {
    i64 pct = points * BASIS / goal;
    return std::min(BASIS, pct);
}

i64 totalPoints(const User &user) {
    i64 total = 0;
    for (const auto &skill : skills()) total += user.points.at(skill);
    return total;
}

i64 totalGoal(const User &user) {
    i64 total = 0;
    for (const auto &skill : skills()) total += user.goals.at(skill);
    return total;
}

std::string levelFor(i64 total) {
    if (total < 100) return "novice";
    if (total < 250) return "developing";
    if (total < 500) return "capable";
    return "confident";
}

WeakSkill weakestSkill(const User &user) {
    WeakSkill weak{skills().front(), skillPct(user.points.at(skills().front()),
                                              user.goals.at(skills().front()))};
    for (std::size_t i = 1; i < skills().size(); ++i) {
        const std::string &skill = skills()[i];
        i64 pct = skillPct(user.points.at(skill), user.goals.at(skill));
        if (pct < weak.pct) weak = WeakSkill{skill, pct};
    }
    return weak;
}

}  // namespace engine

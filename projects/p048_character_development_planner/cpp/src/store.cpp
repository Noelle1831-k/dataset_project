#include "app.hpp"

#include <algorithm>

Skill::Skill(int id_value, const std::string &skill_name, int cost_value,
             int power_value, int tier_value, int req_value)
    : id(id_value), name(skill_name), cost(cost_value), power(power_value),
      tier(tier_value), req_level(req_value), rank(0) {
}

int Skill::score() const {
    if (rank <= 0) {
        return 0;
    }
    return power * rank + (tier - 1) * 10 * rank;
}

PlannerState::PlannerState() : level(1), xp(0), skill_points(0) {
}

void PlannerState::reset(int level_value, int xp_value, int points) {
    level = level_value;
    xp = xp_value;
    skill_points = points;
    skills.clear();
}

Skill *PlannerState::find(int skill_id) {
    for (std::size_t index = 0; index < skills.size(); index += 1) {
        if (skills[index].id == skill_id) {
            return &skills[index];
        }
    }
    return nullptr;
}

const Skill *PlannerState::find(int skill_id) const {
    for (const Skill &skill : skills) {
        if (skill.id == skill_id) {
            return &skill;
        }
    }
    return nullptr;
}

std::vector<const Skill *> PlannerState::learned() const {
    std::vector<const Skill *> result;
    for (const Skill &skill : skills) {
        if (skill.rank > 0) {
            result.push_back(&skill);
        }
    }
    return result;
}

bool PlannerState::add(const Skill &skill) {
    if (static_cast<int>(skills.size()) >= kMaxSkills) {
        return false;
    }
    skills.push_back(skill);
    return true;
}

PlannerState PlannerState::clone() const {
    PlannerState copy;
    copy.level = level;
    copy.xp = xp;
    copy.skill_points = skill_points;
    copy.skills = skills;
    return copy;
}

void PlannerState::restore(const PlannerState &snapshot) {
    level = snapshot.level;
    xp = snapshot.xp;
    skill_points = snapshot.skill_points;
    skills = snapshot.skills;
}

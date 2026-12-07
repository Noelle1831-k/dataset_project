#include "common.hpp"

using namespace std;
using namespace engine;

size_t SkillRegistry::count() const {
    return items.size();
}

bool SkillRegistry::exists(const string& skill_id) const {
    return items.find(skill_id) != items.end();
}

const Skill* SkillRegistry::find(const string& skill_id) const {
    auto found = items.find(skill_id);
    return found == items.end() ? nullptr : &found->second;
}

void SkillRegistry::add(const Skill& value) {
    items[value.skill] = value;
}

void SkillRegistry::put(const Skill& value) {
    items[value.skill] = value;
}

bool SkillRegistry::remove(const string& skill_id) {
    return items.erase(skill_id) > 0;
}

vector<Skill> SkillRegistry::all() const {
    vector<Skill> result;
    result.reserve(items.size());
    for (const auto& entry : items) {
        result.push_back(entry.second);
    }
    return result;
}

Bands SkillRegistry::bands() const {
    Bands counts;
    for (const auto& entry : items) {
        const i64 score = score_of(entry.second);
        if (score <= kReadyLimit) {
            counts.ready += 1;
        } else if (score <= kTrainingLimit) {
            counts.training += 1;
        } else {
            counts.blocked += 1;
        }
    }
    return counts;
}

unordered_map<string, Skill> SkillRegistry::snapshot() const {
    return items;
}

void SkillRegistry::restore(const unordered_map<string, Skill>& state) {
    items = state;
}

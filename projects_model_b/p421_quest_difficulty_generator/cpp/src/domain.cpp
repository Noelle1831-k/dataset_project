#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
bool in_range(i64 value, i64 low, i64 high) {
    return value >= low && value <= high;
}
}  // namespace

i64 engine::compute_score(i64 power, i64 skill, i64 time_limit, i64 tier) {
    const i64 base = (power * 40 + skill * 30) / 100;
    const i64 urgency = ((240 - time_limit) * 15) / 100;
    const i64 tier_bonus = (tier - 1) * 40;
    return base + urgency + tier_bonus;
}

string engine::grade_for(i64 score) {
    if (score <= 150) return "EASY";
    if (score <= 350) return "NORMAL";
    if (score <= 600) return "HARD";
    return "EPIC";
}

Quest engine::build_quest(const string& qid, i64 power, i64 skill, i64 time_limit, i64 tier) {
    if (qid.empty() || !in_range(power, 0, 999) || !in_range(skill, 0, 999) ||
        !in_range(time_limit, 1, 240) || !in_range(tier, 1, 5)) {
        throw EngineError(Status::BadArg);
    }
    Quest quest;
    quest.qid = qid;
    quest.power = power;
    quest.skill = skill;
    quest.time = time_limit;
    quest.tier = tier;
    quest.score = compute_score(power, skill, time_limit, tier);
    quest.grade = grade_for(quest.score);
    return quest;
}

Quest engine::revise_quest(const Quest& quest, optional<i64> power, optional<i64> skill,
                           optional<i64> time_limit, optional<i64> tier) {
    return build_quest(quest.qid, power.value_or(quest.power), skill.value_or(quest.skill),
                       time_limit.value_or(quest.time), tier.value_or(quest.tier));
}

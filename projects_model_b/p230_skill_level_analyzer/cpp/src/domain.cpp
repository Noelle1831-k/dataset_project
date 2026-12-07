#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::compute_score(i64 attr, i64 complexity, i64 progression) {
    return 100 + 3 * attr + 40 * complexity + 2 * (100 - progression);
}

i64 engine::score_of(const Skill& value) {
    return compute_score(value.attr, value.complexity, value.progression);
}

string engine::band_for(i64 score) {
    if (score <= kReadyLimit) {
        return "READY";
    }
    if (score <= kTrainingLimit) {
        return "TRAINING";
    }
    return "BLOCKED";
}

bool engine::build_skill(const string& skill_id, i64 attr, i64 complexity,
                         i64 progression, Skill& out) {
    if (skill_id.empty() || attr < kAttrMin || attr > kAttrMax ||
        complexity < kComplexityMin || complexity > kComplexityMax ||
        progression < kProgressionMin || progression > kProgressionMax) {
        return false;
    }
    out.skill = skill_id;
    out.attr = attr;
    out.complexity = complexity;
    out.progression = progression;
    return true;
}

Skill engine::apply_changes(const Skill& current, const DecodedSkill& fields) {
    Skill changed = current;
    if (fields.has_attr) {
        changed.attr = fields.attr;
    }
    if (fields.has_complexity) {
        changed.complexity = fields.complexity;
    }
    if (fields.has_progression) {
        changed.progression = fields.progression;
    }
    return changed;
}

string engine::render_skill_row(const Skill& value) {
    const i64 score = score_of(value);
    return "SKILL " + value.skill + " score=" + to_string(score) +
           " status=" + band_for(score) + " attr=" + to_string(value.attr) +
           " complexity=" + to_string(value.complexity) +
           " progression=" + to_string(value.progression);
}

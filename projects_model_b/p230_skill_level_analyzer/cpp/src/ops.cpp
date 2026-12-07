#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> OperationEngine::register_skill(
    const map<string, string>& values) {
    DecodedSkill fields;
    if (!decode_skill(values, true, fields)) {
        return {"ERR ARG"};
    }
    if (registry.exists(fields.skill)) {
        return {"ERR EXISTS"};
    }
    Skill record;
    if (!build_skill(fields.skill, fields.attr, fields.complexity,
                     fields.progression, record)) {
        return {"ERR ARG"};
    }
    journal.record(registry, "REGISTER");
    registry.add(record);
    const i64 score = score_of(record);
    return {"OK REGISTER " + record.skill + " score=" + to_string(score) +
            " status=" + band_for(score)};
}

vector<string> OperationEngine::update_skill(
    const map<string, string>& values) {
    DecodedSkill fields;
    if (!decode_skill(values, false, fields)) {
        return {"ERR ARG"};
    }
    const Skill* current = registry.find(fields.skill);
    if (current == nullptr) {
        return {"ERR NOTFOUND"};
    }
    const Skill changed = apply_changes(*current, fields);
    journal.record(registry, "UPDATE");
    registry.put(changed);
    const i64 score = score_of(changed);
    return {"OK UPDATE " + changed.skill + " score=" + to_string(score) +
            " status=" + band_for(score)};
}

vector<string> OperationEngine::remove_skill(
    const map<string, string>& values) {
    if (!has_only_keys(values, {"skill"}) || values.count("skill") == 0) {
        return {"ERR ARG"};
    }
    string skill_id;
    if (!parse_slug(values.at("skill"), skill_id)) {
        return {"ERR ARG"};
    }
    if (!registry.exists(skill_id)) {
        return {"ERR NOTFOUND"};
    }
    journal.record(registry, "REMOVE");
    registry.remove(skill_id);
    return {"OK REMOVE " + skill_id + " remaining=" + to_string(registry.count())};
}

vector<string> OperationEngine::rollback_skills(
    const map<string, string>& values) {
    if (!has_only_keys(values, {"steps"}) || values.count("steps") == 0) {
        return {"ERR ARG"};
    }
    i64 steps = 0;
    if (!parse_int_strict(values.at("steps"), 1, 100, steps)) {
        return {"ERR ARG"};
    }
    if (!journal.rollback(registry, steps)) {
        return {"ERR NOHISTORY"};
    }
    return {"OK ROLLBACK steps=" + to_string(steps) +
            " skills=" + to_string(registry.count())};
}

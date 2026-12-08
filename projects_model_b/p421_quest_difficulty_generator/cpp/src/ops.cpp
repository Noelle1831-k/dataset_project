#include "common.hpp"
using namespace std;
using namespace engine;

OperationResult OperationEngine::register_quest(const vector<Field>& fields) {
    require_keys(fields, {"id", "power", "skill", "time", "tier"});
    const string* raw_id = find_value(fields, "id");
    if (raw_id == nullptr) throw EngineError(Status::Syntax);
    const string qid = parse_id(*raw_id);
    const auto power = optional_int(fields, "power", 0, 999);
    const auto skill = optional_int(fields, "skill", 0, 999);
    const auto time_limit = optional_int(fields, "time", 1, 240);
    const auto tier = optional_int(fields, "tier", 1, 5);
    const Quest quest = build_quest(qid, power.value_or(0), skill.value_or(0),
                                    time_limit.value_or(240), tier.value_or(1));
    if (!registry_.add(quest)) throw EngineError(Status::Duplicate);
    journal_.record_add(qid);
    OperationResult result;
    result.lines.push_back("OK REGISTER id=" + qid + " score=" + to_string(quest.score) +
                           " grade=" + quest.grade + " revision=" + to_string(journal_.revision()));
    return result;
}

OperationResult OperationEngine::update_quest(const vector<Field>& fields) {
    require_keys(fields, {"id", "power", "skill", "time", "tier"});
    const string* raw_id = find_value(fields, "id");
    if (raw_id == nullptr) throw EngineError(Status::Syntax);
    const string qid = parse_id(*raw_id);
    const auto power = optional_int(fields, "power", 0, 999);
    const auto skill = optional_int(fields, "skill", 0, 999);
    const auto time_limit = optional_int(fields, "time", 1, 240);
    const auto tier = optional_int(fields, "tier", 1, 5);
    if (!power && !skill && !time_limit && !tier) throw EngineError(Status::BadArg);
    const auto prior = registry_.get(qid);
    if (!prior) throw EngineError(Status::NotFound);
    const Quest quest = revise_quest(*prior, power, skill, time_limit, tier);
    journal_.record_modify(*prior);
    registry_.replace(quest);
    OperationResult result;
    result.lines.push_back("OK UPDATE id=" + qid + " score=" + to_string(quest.score) +
                           " grade=" + quest.grade + " revision=" + to_string(journal_.revision()));
    return result;
}

OperationResult OperationEngine::remove_quest(const vector<Field>& fields) {
    require_keys(fields, {"id"});
    const string* raw_id = find_value(fields, "id");
    if (raw_id == nullptr) throw EngineError(Status::Syntax);
    const string qid = parse_id(*raw_id);
    const auto removed = registry_.remove(qid);
    if (!removed) throw EngineError(Status::NotFound);
    journal_.record_delete(*removed);
    OperationResult result;
    result.lines.push_back("OK REMOVE id=" + qid + " remaining=" +
                           to_string(registry_.count()) + " revision=" +
                           to_string(journal_.revision()));
    return result;
}

OperationResult OperationEngine::rollback_quest(const vector<Field>& fields) {
    require_keys(fields, {"steps"});
    const int steps = static_cast<int>(int_field(fields, "steps", 1, 10000, 1));
    const int restored = journal_.rollback(steps, registry_);
    OperationResult result;
    result.lines.push_back("OK ROLLBACK steps=" + to_string(restored) + " revision=" +
                           to_string(journal_.revision()) + " restored=" +
                           to_string(restored));
    return result;
}

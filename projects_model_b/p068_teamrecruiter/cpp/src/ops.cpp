#include "common.hpp"
using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry& registry, JournalLog& journal)
    : registry_(registry), journal_(journal) {}

JournalState OperationEngine::snapshot() const {
    return {budget_, registry_.snapshot()};
}

void OperationEngine::record_state() {
    journal_.record(snapshot());
}

vector<string> OperationEngine::init(const Pairs& pairs) {
    string error = has_only_keys(pairs, {"budget", "slots"});
    if (!error.empty()) return {error};
    IntResult budget = decode_int(pairs, "budget", 0, MAX_BUDGET);
    if (!budget.ok) return {budget.error};
    IntResult slots = decode_int(pairs, "slots", 1, MAX_SLOTS);
    if (!slots.ok) return {slots.error};
    budget_ = budget.value;
    slots_ = slots.value;
    initialized_ = true;
    registry_.clear();
    journal_.reset(snapshot());
    return {"OK INIT budget=" + to_string(budget_) + " slots=" + to_string(slots_)};
}

vector<string> OperationEngine::sign(const Pairs& pairs) {
    if (!initialized_) return {"ERR NO_INIT"};
    string error = reject_unknown(pairs,
        {"id", "name", "role", "age", "skill", "potential", "fee"});
    if (!error.empty()) return {error};
    vector<string> required = {"id", "name", "role", "age", "skill", "potential", "fee"};
    for (const auto& key : required) {
        if (pairs.find(key) == pairs.end()) return {"ERR MISSING_ARG"};
    }
    const string& id = pairs.at("id");
    const string& name = pairs.at("name");
    if (!identifier_ok(id) || !identifier_ok(name)) return {"ERR SYNTAX"};
    string role = normalise_role(pairs.at("role"));
    if (role.empty()) return {"ERR ROLE"};
    IntResult age = decode_int(pairs, "age", MIN_AGE, MAX_AGE);
    if (!age.ok) return {age.error};
    IntResult skill = decode_int(pairs, "skill", MIN_RATING, MAX_RATING);
    if (!skill.ok) return {skill.error};
    IntResult potential = decode_int(pairs, "potential", MIN_RATING, MAX_RATING);
    if (!potential.ok) return {potential.error};
    IntResult fee = decode_int(pairs, "fee", 0, MAX_FEE);
    if (!fee.ok) return {fee.error};
    if (registry_.find(id) != nullptr) return {"ERR DUP_ID"};
    if (static_cast<i64>(registry_.count()) >= slots_) return {"ERR ROSTER_FULL"};
    if (fee.value > budget_) return {"ERR BUDGET"};
    Player player = create_player(id, name, role, age.value, skill.value,
                                  potential.value, fee.value);
    registry_.add(player);
    budget_ -= fee.value;
    record_state();
    return {"OK SIGN id=" + id + " overall=" + to_string(player.score) +
            " budget=" + to_string(budget_) +
            " roster=" + to_string(registry_.count())};
}

vector<string> OperationEngine::train(const Pairs& pairs) {
    if (!initialized_) return {"ERR NO_INIT"};
    string error = has_only_keys(pairs, {"id", "gain"});
    if (!error.empty()) return {error};
    Player* player = registry_.find(pairs.at("id"));
    if (player == nullptr) return {"ERR NOT_FOUND"};
    IntResult gain = decode_int(pairs, "gain", 1, 10);
    if (!gain.ok) return {gain.error};
    if (player->skill >= MAX_RATING) return {"ERR MAXED"};
    i64 effective = min(gain.value, MAX_RATING - player->skill);
    i64 cost = effective * 250;
    if (cost > budget_) return {"ERR BUDGET"};
    player->skill += effective;
    player->score = overall_score(*player);
    budget_ -= cost;
    record_state();
    return {"OK TRAIN id=" + player->id + " skill=" + to_string(player->skill) +
            " cost=" + to_string(cost) + " budget=" + to_string(budget_)};
}

vector<string> OperationEngine::release(const Pairs& pairs) {
    if (!initialized_) return {"ERR NO_INIT"};
    string error = has_only_keys(pairs, {"id"});
    if (!error.empty()) return {error};
    optional<Player> removed = registry_.remove(pairs.at("id"));
    if (!removed.has_value()) return {"ERR NOT_FOUND"};
    i64 refund = removed->fee / 4;
    budget_ += refund;
    record_state();
    return {"OK RELEASE id=" + removed->id + " refund=" + to_string(refund) +
            " budget=" + to_string(budget_) +
            " roster=" + to_string(registry_.count())};
}

vector<string> OperationEngine::rollback(const Pairs& pairs) {
    if (!initialized_) return {"ERR NO_INIT"};
    string error = has_only_keys(pairs, {"steps"});
    if (!error.empty()) return {error};
    IntResult steps = decode_int(pairs, "steps", 1, MAX_JOURNAL_STEPS);
    if (!steps.ok) return {steps.error};
    optional<JournalState> restored = journal_.rollback(static_cast<size_t>(steps.value));
    if (!restored.has_value()) return {"ERR ROLLBACK_RANGE"};
    budget_ = restored->budget;
    registry_.restore(restored->players);
    return {"OK ROLLBACK steps=" + to_string(steps.value) +
            " roster=" + to_string(registry_.count()) +
            " budget=" + to_string(budget_)};
}

Registry& OperationEngine::registry() { return registry_; }
const Registry& OperationEngine::registry() const { return registry_; }
bool OperationEngine::initialized() const { return initialized_; }
i64 OperationEngine::budget() const { return budget_; }
i64 OperationEngine::slots() const { return slots_; }

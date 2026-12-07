#include "common.hpp"

namespace engine {
using namespace std;

vector<string> OperationEngine::init(i64 capacity) {
    repo_.reset(capacity);
    journal_.clear();
    return {"OK INIT capacity=" + to_string(capacity) + " count=0"};
}

OpResult OperationEngine::registerUnit(const string &eid, const string &role,
                                       i64 hp, i64 atk) {
    if (repo_.get(eid) != nullptr) {
        return {false, Status::Duplicate, {}};
    }
    Unit unit = makeUnit(eid, role, hp, atk);
    if (unit.eid.empty()) {
        return {false, Status::BadValue, {}};
    }
    if (repo_.count() >= repo_.capacity()) {
        return {false, Status::Full, {}};
    }
    journal_.record(repo_);
    repo_.add(unit);
    return {true, Status::Ok, {"OK REGISTER id=" + eid + " role=" + role +
        " hp=" + to_string(hp) + " atk=" + to_string(atk)}};
}

OpResult OperationEngine::engage(const string &attackerId,
                                 const string &targetId, i64 power) {
    if (attackerId == targetId) {
        return {false, Status::SameId, {}};
    }
    Unit *attacker = repo_.get(attackerId);
    Unit *target = repo_.get(targetId);
    if (attacker == nullptr || target == nullptr) {
        return {false, Status::NotFound, {}};
    }
    if (!isAlive(*attacker)) {
        return {false, Status::Kia, {}};
    }
    if (!isAlive(*target)) {
        return {false, Status::TargetDown, {}};
    }
    journal_.record(repo_);
    i64 damage = attacker->atk + power;
    applyDamage(*target, damage);
    if (!isAlive(*target)) {
        attacker->kills += 1;
    }
    return {true, Status::Ok, {"HIT attacker=" + attackerId + " target=" +
        targetId + " damage=" + to_string(damage) + " hp=" +
        to_string(target->hp) + " status=" + target->status}};
}

OpResult OperationEngine::removeUnit(const string &eid) {
    if (repo_.get(eid) == nullptr) {
        return {false, Status::NotFound, {}};
    }
    journal_.record(repo_);
    repo_.remove(eid);
    return {true, Status::Ok, {"OK REMOVE id=" + eid}};
}

vector<string> OperationEngine::rollback(i64 steps) {
    i64 actual = journal_.undo(repo_, steps);
    return {"OK ROLLBACK undone=" + to_string(actual) + " journal=" +
        to_string(journal_.remaining()) + " count=" + to_string(repo_.count())};
}

Registry &OperationEngine::registry() {
    return repo_;
}
}  // namespace engine

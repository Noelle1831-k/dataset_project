#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

string decodeArg(const string& raw, i64 low, i64 high, i64& value) {
    if (!parseInteger(raw, value)) {
        return "ERR NUMBER";
    }
    if (value < low || value > high) {
        return "ERR RANGE";
    }
    return "";
}

string milestoneSuffix(i64 oldValue, i64 newValue) {
    return oldValue < MILESTONE && newValue >= MILESTONE ? " MILESTONE" : "";
}

}  // namespace

string OperationEngine::registerPet(const vector<string>& args) {
    if (args.size() != 5) return "ERR SYNTAX";
    const string& petId = args[0];
    if (!validId(petId)) return "ERR ID";
    int species = speciesCode(lowercase(args[1]));
    if (species < 0) return "ERR SPECIES";
    i64 power = 0;
    i64 speed = 0;
    i64 bond = 0;
    string error = decodeArg(args[2], 0, MAX_STAT, power);
    if (!error.empty()) return error;
    error = decodeArg(args[3], 0, MAX_STAT, speed);
    if (!error.empty()) return error;
    error = decodeArg(args[4], 0, MAX_STAT, bond);
    if (!error.empty()) return error;
    if (registry_.contains(petId)) return "ERR DUPLICATE";
    if (registry_.count() >= REGISTRY_CAP) return "ERR RANGE";
    Pet pet(petId, species, power, speed, bond);
    journal_.record(registry_);
    registry_.add(pet);
    return "OK REGISTER " + petId + " total=" + to_string(pet.total());
}

string OperationEngine::train(const vector<string>& args) {
    if (args.size() != 3) return "ERR SYNTAX";
    const string& petId = args[0];
    if (!validId(petId)) return "ERR ID";
    int skill = skillCode(lowercase(args[1]));
    if (skill < 0) return "ERR SKILL";
    i64 amount = 0;
    string error = decodeArg(args[2], 1, MAX_TRAIN, amount);
    if (!error.empty()) return error;
    const Pet* pet = registry_.find(petId);
    if (pet == nullptr) return "ERR NOT_FOUND";
    i64 oldValue = pet->skill(skill);
    i64 newValue = clampStat(oldValue + amount);
    Pet updated = pet->withSkill(skill, newValue);
    journal_.record(registry_);
    registry_.replace(updated);
    return "OK TRAIN " + petId + " " + skillName(skill) + "=" +
           to_string(newValue) + milestoneSuffix(oldValue, newValue);
}

string OperationEngine::remove(const vector<string>& args) {
    if (args.size() != 1) return "ERR SYNTAX";
    const string& petId = args[0];
    if (!validId(petId)) return "ERR ID";
    if (!registry_.contains(petId)) return "ERR NOT_FOUND";
    journal_.record(registry_);
    registry_.remove(petId);
    return "OK REMOVE " + petId;
}

string OperationEngine::rollback(const vector<string>& args) {
    if (args.size() != 1) return "ERR SYNTAX";
    i64 steps = 0;
    string error = decodeArg(args[0], 1, HISTORY_CAP, steps);
    if (!error.empty()) return error;
    if (!journal_.canRollback(static_cast<int>(steps))) return "ERR NO_HISTORY";
    journal_.rollback(registry_, static_cast<int>(steps));
    return "OK ROLLBACK " + to_string(steps) + " count=" +
           to_string(registry_.count());
}

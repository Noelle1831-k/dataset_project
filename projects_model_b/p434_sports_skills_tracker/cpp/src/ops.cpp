#include "common.hpp"
using namespace std;
using namespace engine;

static bool same_keys(const unordered_map<string, string> &kv, initializer_list<const char *> expected) {
    if (kv.size() != expected.size()) return false;
    for (const char *key : expected) {
        if (kv.count(string(key)) == 0) return false;
    }
    return true;
}

vector<string> OperationEngine::register_skill(const vector<string> &tokens) {
    unordered_map<string, string> kv;
    if (!split_kv(tokens, kv) || !same_keys(kv, {"id", "name", "sport", "level", "target"})) return {"ERR SYNTAX"};
    i64 level = 0, target = 0;
    if (!bounded_int(kv["level"], 1, 5, level) || !bounded_int(kv["target"], 1, 100000, target)) return {"ERR ARG"};
    for (const string &key : {"id", "name", "sport"}) {
        if (!valid_atom(kv[key])) return {"ERR ARG"};
    }
    if (registry_.find(kv["id"]) != nullptr) return {"ERR EXISTS"};
    Skill record;
    if (!build_skill(kv["id"], kv["name"], kv["sport"], level, target, record)) return {"ERR ARG"};
    journal_.record(registry_.snapshot());
    registry_.add(record);
    return {"OK REGISTERED " + record.sid};
}

vector<string> OperationEngine::log_skill(const vector<string> &tokens) {
    unordered_map<string, string> kv;
    if (!split_kv(tokens, kv) || !same_keys(kv, {"id", "reps", "score"})) return {"ERR SYNTAX"};
    i64 reps = 0, score = 0;
    if (!bounded_int(kv["reps"], 1, 10000, reps) || !bounded_int(kv["score"], 0, 100, score)) return {"ERR ARG"};
    Skill *record = registry_.find(kv["id"]);
    if (record == nullptr) return {"ERR NOT_FOUND"};
    journal_.record(registry_.snapshot());
    record->reps += reps;
    record->sessions += 1;
    record->best = max(record->best, score);
    record->last = score;
    return {"OK LOGGED " + record->sid + " mastery=" + to_string(mastery_bp(*record))};
}

vector<string> OperationEngine::update_skill(const vector<string> &tokens) {
    unordered_map<string, string> kv;
    if (!split_kv(tokens, kv) || kv.count("id") == 0) return {"ERR SYNTAX"};
    for (const auto &entry : kv) {
        if (entry.first != "id" && entry.first != "target" && entry.first != "level") return {"ERR SYNTAX"};
    }
    if (kv.size() == 1) return {"ERR ARG"};
    bool has_level = kv.count("level") != 0;
    bool has_target = kv.count("target") != 0;
    i64 level = 0, target = 0;
    if (has_level && !bounded_int(kv["level"], 1, 5, level)) return {"ERR ARG"};
    if (has_target && !bounded_int(kv["target"], 1, 100000, target)) return {"ERR ARG"};
    Skill *record = registry_.find(kv["id"]);
    if (record == nullptr) return {"ERR NOT_FOUND"};
    journal_.record(registry_.snapshot());
    if (has_level) record->level = level;
    if (has_target) record->target = target;
    return {"OK UPDATED " + record->sid};
}

vector<string> OperationEngine::remove_skill(const vector<string> &tokens) {
    unordered_map<string, string> kv;
    if (!split_kv(tokens, kv) || !same_keys(kv, {"id"})) return {"ERR SYNTAX"};
    if (registry_.find(kv["id"]) == nullptr) return {"ERR NOT_FOUND"};
    journal_.record(registry_.snapshot());
    registry_.remove(kv["id"]);
    return {"OK REMOVED " + kv["id"]};
}

vector<string> OperationEngine::rollback(const vector<string> &tokens) {
    i64 steps = 1;
    if (!tokens.empty()) {
        unordered_map<string, string> kv;
        if (!split_kv(tokens, kv) || !same_keys(kv, {"steps"})) return {"ERR SYNTAX"};
        if (!bounded_int(kv["steps"], 1, 1000, steps)) return {"ERR ARG"};
    }
    State state;
    if (!journal_.undo(steps, state)) return {"ERR EMPTY"};
    registry_.restore(state);
    return {"OK ROLLBACK " + to_string(steps)};
}

#include "common.hpp"

using namespace std;

namespace engine {

namespace {

[[noreturn]] void ops_fail(Status code, const string &detail) {
    throw CliError{code, detail};
}

const string &required_field(const map<string, string> &pairs, const string &key) {
    auto it = pairs.find(key);
    if (it == pairs.end()) {
        ops_fail(Status::ArgRequired, "missing " + key);
    }
    return it->second;
}

}  // namespace

i64 ops_journal_steps_max() {
    return 32;
}

string ops_pressure(i64 total) {
    if (total >= 100000000000LL) {
        return "critical";
    }
    if (total >= 1000000000LL) {
        return "watch";
    }
    return "ok";
}

string OperationEngine::register_entity(const map<string, string> &pairs) {
    Entity entity = dom_build(pairs);
    if (registry.get(entity.id) != nullptr) {
        ops_fail(Status::Existing, "duplicate id");
    }
    vector<Entity> snap = registry.snapshot();
    registry.add(entity);
    journal.push("REGISTER", snap);
    return "OK REGISTER id=" + entity.id + " count=" + to_string(registry.count())
           + " total=" + to_string(registry.total_bytes());
}

string OperationEngine::update_entity(const map<string, string> &pairs) {
    string id = lex_id(required_field(pairs, "id"));
    const Entity &base = registry.require(id);
    Entity entity = dom_update(base, pairs);
    vector<Entity> snap = registry.snapshot();
    registry.replace(entity);
    journal.push("UPDATE", snap);
    return "OK UPDATE id=" + entity.id + " bytes=" + to_string(entity.bytes)
           + " files=" + to_string(entity.files) + " depth=" + to_string(entity.depth)
           + " tier=" + entity.tier + " status=" + entity.status;
}

string OperationEngine::remove_entity(const map<string, string> &pairs) {
    string id = lex_id(required_field(pairs, "id"));
    registry.require(id);
    vector<Entity> snap = registry.snapshot();
    Entity entity = registry.remove(id);
    journal.push("REMOVE", snap);
    return "OK REMOVE id=" + entity.id + " removed=" + to_string(entity.bytes)
           + " count=" + to_string(registry.count()) + " total="
           + to_string(registry.total_bytes());
}

string OperationEngine::rollback(const map<string, string> &pairs) {
    auto it = pairs.find("steps");
    string raw = it == pairs.end() ? string("1") : it->second;
    i64 steps = lex_int(raw, "steps", 1, ops_journal_steps_max());
    string label = journal.rollback(registry, steps);
    return "OK ROLLBACK steps=" + to_string(steps) + " undone=" + label
           + " count=" + to_string(registry.count()) + " total="
           + to_string(registry.total_bytes()) + " depth=" + to_string(journal.depth());
}

}  // namespace engine

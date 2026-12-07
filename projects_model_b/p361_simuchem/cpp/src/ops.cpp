#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

Reaction &OperationEngine::lookup(const string &ident) {
    Reaction *item = registry_.get(ident);
    if (item == nullptr) {
        throw ProtocolError("NOT_FOUND");
    }
    return *item;
}

vector<string> OperationEngine::define(const map<string, string> &fields) {
    lex_require_keys(fields, {"id", "atoms", "temp", "pressure", "catalyst"});
    string ident = lex_id(fields);
    int atoms = lex_required_int(fields, "atoms", 1, 500);
    int temp = lex_required_int(fields, "temp", 0, 1000);
    int pressure = lex_required_int(fields, "pressure", 1, 1000);
    int catalyst = lex_required_int(fields, "catalyst", 0, 100);
    if (registry_.contains(ident)) {
        throw ProtocolError("DUPLICATE");
    }
    Reaction item = dom_build(ident, atoms, temp, pressure, catalyst);
    journal_.record(registry_);
    registry_.add(item);
    return {"OK DEFINED id=" + ident + " atoms=" + to_string(atoms) +
            " temp=" + to_string(temp) + " pressure=" + to_string(pressure) +
            " catalyst=" + to_string(catalyst) +
            " score=" + to_string(item.score)};
}

vector<string> OperationEngine::run(const map<string, string> &fields) {
    lex_require_keys(fields, {"id", "cycles"});
    string ident = lex_id(fields);
    int cycles = lex_optional_int(fields, "cycles", 1, 20, 1);
    Reaction &item = lookup(ident);
    journal_.record(registry_);
    RunResult result = dom_simulate(item, cycles);
    return {"OK RUN id=" + ident + " cycles=" + to_string(cycles) +
            " yield=" + to_string(result.yield_bp) +
            " energy=" + to_string(result.energy) +
            " score=" + to_string(result.score) +
            " runs=" + to_string(item.runs)};
}

vector<string> OperationEngine::update(const map<string, string> &fields) {
    lex_require_keys(fields, {"id", "field", "value"});
    string ident = lex_id(fields);
    auto found = fields.find("field");
    if (found == fields.end()) {
        throw ProtocolError("ARG");
    }
    int low = 0;
    int high = 0;
    if (!dom_field_limits(found->second, low, high)) {
        throw ProtocolError("ARG");
    }
    int value = lex_required_int(fields, "value", low, high);
    Reaction &item = lookup(ident);
    journal_.record(registry_);
    if (found->second == "atoms") {
        item.atoms = value;
    } else if (found->second == "temp") {
        item.temp = value;
    } else if (found->second == "pressure") {
        item.pressure = value;
    } else {
        item.catalyst = value;
    }
    dom_rebalance(item);
    return {"OK UPDATED id=" + ident + " field=" + found->second +
            " value=" + to_string(value) + " score=" + to_string(item.score)};
}

vector<string> OperationEngine::remove(const map<string, string> &fields) {
    lex_require_keys(fields, {"id"});
    string ident = lex_id(fields);
    lookup(ident);
    journal_.record(registry_);
    registry_.remove(ident);
    return {"OK REMOVED id=" + ident};
}

vector<string> OperationEngine::rollback(const map<string, string> &fields) {
    lex_require_keys(fields, {"steps"});
    int steps = lex_required_int(fields, "steps", 1, 100);
    if (!journal_.can_rollback(steps)) {
        throw ProtocolError("STATE");
    }
    int popped = 0;
    Snapshot state = journal_.rollback(steps, popped);
    registry_.restore(state);
    return {"OK ROLLBACK steps=" + to_string(popped) +
            " rev=" + to_string(journal_.revision)};
}

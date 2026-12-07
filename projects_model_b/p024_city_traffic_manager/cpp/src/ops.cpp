#include "common.hpp"

using namespace std;

namespace engine {
namespace ops {

vector<string> OperationEngine::init(const Command &command) {
    lex::rejectExtra(command, {"cap", "mode"});
    i64 cap = lex::hasField(command, "cap") ?
        lex::uintValue(command.fields.at("cap"), 1000) : 100;
    Mode mode = lex::hasField(command, "mode") ?
        dom::modeOf(command.fields.at("mode")) : Mode::Balanced;
    if (cap < 1) throw EngineError("ARG");
    registry_.configure(cap, mode);
    journal_.clear();
    return {"OK INIT cap=" + to_string(cap) + " mode=" + dom::modeName(mode)};
}

vector<string> OperationEngine::add(const Command &command) {
    lex::rejectExtra(command, {"id", "kind", "zone", "flow", "capacity"});
    string ident = lex::identifier(lex::requireField(command, "id"));
    if (registry_.find(ident) != nullptr) throw EngineError("DUPLICATE");
    if (registry_.count() >= registry_.capacity()) throw EngineError("CAPACITY");
    Kind kind = dom::kindOf(lex::requireField(command, "kind"));
    Zone zone = dom::zoneOf(lex::requireField(command, "zone"));
    i64 flow = lex::uintValue(lex::requireField(command, "flow"));
    i64 capacity = lex::uintValue(lex::requireField(command, "capacity"));
    Asset asset = dom::build(ident, kind, zone, flow, capacity);
    registry_.insert(asset);
    registry_.bump();
    journal_.recordAdd(ident);
    i64 util = dom::utilization(asset);
    return {"OK ADD id=" + ident + " util=" + to_string(util) +
            " level=" + dom::levelName(dom::levelOf(util))};
}

vector<string> OperationEngine::update(const Command &command) {
    lex::rejectExtra(command, {"id", "flow", "capacity", "zone"});
    string ident = lex::identifier(lex::requireField(command, "id"));
    Asset *asset = registry_.find(ident);
    if (asset == nullptr) throw EngineError("NOT_FOUND");
    if (!lex::hasField(command, "flow") && !lex::hasField(command, "capacity") &&
        !lex::hasField(command, "zone")) {
        throw EngineError("ARG");
    }
    bool hasFlow = lex::hasField(command, "flow");
    bool hasCapacity = lex::hasField(command, "capacity");
    bool hasZone = lex::hasField(command, "zone");
    i64 flow = hasFlow ? lex::uintValue(command.fields.at("flow")) : 0;
    i64 capacity = hasCapacity ? lex::uintValue(command.fields.at("capacity")) : 0;
    Zone zone = hasZone ? dom::zoneOf(command.fields.at("zone")) : Zone::North;
    Asset prior = *asset;
    dom::revise(*asset, hasFlow, flow, hasCapacity, capacity, hasZone, zone);
    journal_.recordUpdate(prior);
    registry_.bump();
    i64 util = dom::utilization(*asset);
    return {"OK UPDATE id=" + ident + " util=" + to_string(util) +
            " level=" + dom::levelName(dom::levelOf(util))};
}

vector<string> OperationEngine::remove(const Command &command) {
    lex::rejectExtra(command, {"id"});
    string ident = lex::identifier(lex::requireField(command, "id"));
    Asset prior{};
    if (!registry_.remove(ident, &prior)) throw EngineError("NOT_FOUND");
    registry_.bump();
    journal_.recordRemove(prior);
    return {"OK REMOVE id=" + ident};
}

void OperationEngine::replay(const jrn::Entry &entry) {
    if (entry.op == jrn::Op::Add) {
        registry_.remove(entry.ident);
    } else if (entry.op == jrn::Op::Update) {
        Asset *current = registry_.find(entry.ident);
        if (current != nullptr) *current = entry.asset;
    } else if (entry.op == jrn::Op::Remove) {
        registry_.insert(entry.asset);
    }
}

vector<string> OperationEngine::rollback(const Command &command) {
    lex::rejectExtra(command, {"n"});
    i64 count = lex::hasField(command, "n") ?
        lex::uintValue(command.fields.at("n"), 100) : 1;
    if (count < 1) throw EngineError("ARG");
    vector<jrn::Entry> taken;
    if (!journal_.popLast(count, &taken)) throw EngineError("ROLLBACK");
    for (auto it = taken.rbegin(); it != taken.rend(); ++it) replay(*it);
    registry_.rewind(count);
    return {"OK ROLLBACK n=" + to_string(count) + " tick=" +
            to_string(registry_.tick())};
}

vector<string> OperationEngine::apply(const Command &command) {
    if (command.verb == "INIT") return init(command);
    if (command.verb == "ADD") return add(command);
    if (command.verb == "UPDATE") return update(command);
    if (command.verb == "REMOVE") return remove(command);
    if (command.verb == "ROLLBACK") return rollback(command);
    throw EngineError("UNKNOWN");
}

reg::Registry &OperationEngine::registry() { return registry_; }
const reg::Registry &OperationEngine::registry() const { return registry_; }
const jrn::Journal &OperationEngine::journal() const { return journal_; }

}  // namespace ops
}  // namespace engine

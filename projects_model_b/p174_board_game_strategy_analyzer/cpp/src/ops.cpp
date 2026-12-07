#include "common.hpp"
using namespace std;
namespace engine {
OperationEngine::OperationEngine(Registry& registry, JournalLog& journal)
    : registry_(registry), journal_(journal) {}
vector<string> OperationEngine::add(const Fields& fields) {
    requireFields(fields, {"id", "name", "archetype", "games", "wins"});
    const string archetype = normalizeArchetype(fields.at("archetype"));
    Strategy item = makeStrategy(fields.at("id"), fields.at("name"), archetype,
                                 asInt(fields.at("games")), asInt(fields.at("wins")));
    if (registry_.get(item.id) != nullptr) throw EngineError("ERR DOMAIN");
    journal_.record(registry_);
    registry_.put(item);
    return {"OK REGISTERED " + item.id};
}
vector<string> OperationEngine::update(const Fields& fields) {
    requireFields(fields, {"id", "games", "wins"});
    const Strategy* current = registry_.get(fields.at("id"));
    if (current == nullptr) throw EngineError("ERR NOT_FOUND");
    pair<i64, i64> next = applyDelta(current->games, current->wins,
                                    asInt(fields.at("games")), asInt(fields.at("wins")));
    Strategy updated = makeStrategy(current->id, current->name, current->archetype, next.first, next.second);
    journal_.record(registry_);
    registry_.put(updated);
    ostringstream out;
    out << "OK UPDATED " << updated.id << " rate=" << updated.rate
        << " games=" << updated.games << " wins=" << updated.wins;
    return {out.str()};
}
vector<string> OperationEngine::remove(const Fields& fields) {
    requireFields(fields, {"id"});
    if (registry_.get(fields.at("id")) == nullptr) throw EngineError("ERR NOT_FOUND");
    journal_.record(registry_);
    registry_.remove(fields.at("id"));
    return {"OK REMOVED " + fields.at("id")};
}
vector<string> OperationEngine::rollback(const Fields& fields) {
    requireFields(fields, {"n"});
    i64 steps = asInt(fields.at("n"));
    if (steps < 0) throw EngineError("ERR ARG");
    i64 actual = journal_.rollback(registry_, steps);
    ostringstream out;
    out << "OK ROLLED_BACK n=" << actual << " depth=" << journal_.depth();
    return {out.str()};
}
vector<string> OperationEngine::detail(const Fields& fields) {
    requireFields(fields, {"id"});
    const Strategy* item = registry_.get(fields.at("id"));
    if (item == nullptr) throw EngineError("ERR NOT_FOUND");
    return {"OK STRATEGY " + publicRow(*item)};
}
}

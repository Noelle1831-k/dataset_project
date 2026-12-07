#include "common.hpp"

#include <string>

using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry &registry, JournalLog &journal)
    : registry_(registry), journal_(journal) {}

void OperationEngine::requireActive() const {
    if (!registry_.active()) throw LexError("STATE");
}

string OperationEngine::initialize(const map<string, string> &fields) {
    i64 budget = parseInt(fields, "budget", 1000, 0, 1000000);
    registry_.reset(budget);
    journal_.clear();
    return "OK INIT treasury=" + to_string(budget) + " tick=0 buildings=0";
}

string OperationEngine::build(const map<string, string> &fields) {
    requireActive();
    string ident = parseIdent(fields, "id");
    string kind = parseIdent(fields, "kind");
    string district = parseIdent(fields, "district");
    if (registry_.count() >= 256) throw LexError("LIMIT");
    if (registry_.get(ident) != nullptr) throw LexError("EXISTS");
    Building building = makeBuilding(ident, kind, district);
    i64 cost = profileFor(building.kind).cost;
    if (registry_.raw().treasury < cost) throw LexError("FUNDS");
    journal_.record(registry_.snapshot(), "BUILD");
    registry_.raw().treasury -= cost;
    registry_.add(building);
    return "OK BUILD id=" + ident + " kind=" + kindName(building.kind) +
           " district=" + building.district + " level=1 cost=" + to_string(cost) +
           " treasury=" + to_string(registry_.raw().treasury);
}

string OperationEngine::upgrade(const map<string, string> &fields) {
    requireActive();
    string ident = parseIdent(fields, "id");
    Building *building = registry_.get(ident);
    if (building == nullptr) throw LexError("NOT_FOUND");
    if (building->level >= 5) throw LexError("LIMIT");
    i64 cost = profileFor(building->kind).upgrade * building->level;
    if (registry_.raw().treasury < cost) throw LexError("FUNDS");
    journal_.record(registry_.snapshot(), "UPGRADE");
    registry_.raw().treasury -= cost;
    building->level += 1;
    return "OK UPGRADE id=" + ident + " level=" + to_string(building->level) +
           " cost=" + to_string(cost) +
           " treasury=" + to_string(registry_.raw().treasury);
}

string OperationEngine::demolish(const map<string, string> &fields) {
    requireActive();
    string ident = parseIdent(fields, "id");
    Building *building = registry_.get(ident);
    if (building == nullptr) throw LexError("NOT_FOUND");
    i64 refund = profileFor(building->kind).cost * building->level / 4;
    journal_.record(registry_.snapshot(), "DEMOLISH");
    registry_.remove(ident);
    registry_.raw().treasury += refund;
    return "OK DEMOLISH id=" + ident + " refund=" + to_string(refund) +
           " treasury=" + to_string(registry_.raw().treasury) +
           " buildings=" + to_string(registry_.count());
}

string OperationEngine::step(const map<string, string> &fields) {
    requireActive();
    int ticks = static_cast<int>(parseInt(fields, "n", 1, 1, 20));
    journal_.record(registry_.snapshot(), "STEP");
    i64 revenue = 0;
    i64 upkeep = 0;
    for (int index = 0; index < ticks; ++index) {
        Totals totals = registry_.totals();
        revenue = totals.tax;
        upkeep = totals.upkeep;
        CityState &state = registry_.raw();
        state.treasury += revenue - upkeep;
        state.population = movePopulation(
            state.population, targetPopulation(totals.capacity, totals.jobs));
        i64 goal = happinessTarget(state.population, totals.capacity, totals.jobs);
        state.happiness = moveHappiness(state.happiness, goal);
        state.tick += 1;
    }
    const CityState &state = registry_.raw();
    return "OK STEP ticks=" + to_string(ticks) + " tick=" + to_string(state.tick) +
           " treasury=" + to_string(state.treasury) +
           " population=" + to_string(state.population) +
           " happiness=" + to_string(state.happiness) +
           " revenue=" + to_string(revenue) + " upkeep=" + to_string(upkeep);
}

string OperationEngine::rollback(const map<string, string> &fields) {
    requireActive();
    int amount = static_cast<int>(parseInt(fields, "n", 1, 1, 10));
    if (!journal_.canRollback(amount)) throw LexError("EMPTY");
    for (int index = 0; index < amount; ++index) {
        registry_.restore(journal_.popLast());
    }
    const CityState &state = registry_.raw();
    return "OK ROLLBACK steps=" + to_string(amount) +
           " tick=" + to_string(state.tick) +
           " treasury=" + to_string(state.treasury) +
           " buildings=" + to_string(registry_.count());
}

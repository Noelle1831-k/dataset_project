#include "common.hpp"

namespace engine {

using namespace std;

namespace {

const vector<string> kDeployKeys = {"side", "cls", "str", "morale", "zone"};

i64 zoneGap(i64 left, i64 right) {
    const i64 delta = left - right;
    return delta < 0 ? -delta : delta;
}

}  // namespace

OperationEngine::OperationEngine(Registry &registryRef, JournalLog &journalRef)
    : registry(registryRef), journal(journalRef) {}

void OperationEngine::ready() const {
    if (!registry.initialized()) {
        throw EngineError("STATE");
    }
}

vector<string> OperationEngine::initialize(const vector<string> &args) {
    const vector<Field> fields = parseFields(args, {"zones"});
    const int zones = static_cast<int>(decodeInt(requireField(fields, "zones"), 1, MAX_ZONES));
    registry.reset(zones);
    journal.clear();
    return {"OK INIT zones=" + to_string(zones) + " tick=0"};
}

vector<string> OperationEngine::deploy(const vector<string> &args) {
    ready();
    const vector<Field> fields = parseFields(args, kDeployKeys);
    const Unit unit = buildUnit(registry.nextSeq, fields);
    if (unit.zone > registry.zones) {
        throw EngineError("RANGE");
    }
    if (registry.units.size() >= static_cast<size_t>(MAX_UNITS)) {
        throw EngineError("LIMIT");
    }
    journal.record(registry.snapshot());
    registry.append(unit);
    return {"OK DEPLOY id=" + unit.uid + " side=" + unit.side + " cls=" + unit.cls
            + " str=" + to_string(unit.strength) + " morale=" + to_string(unit.morale)
            + " zone=" + to_string(unit.zone) + " tick=" + to_string(registry.tick)};
}

vector<string> OperationEngine::move(const vector<string> &args) {
    ready();
    const vector<Field> fields = parseFields(args, {"id", "zone"});
    const int target = static_cast<int>(decodeInt(requireField(fields, "zone"), 1, registry.zones));
    Unit &unit = registry.requireUnit(requireField(fields, "id"));
    const i64 cost = zoneGap(unit.zone, target) * 2;
    if (unit.morale < cost) {
        throw EngineError("MORALE");
    }
    journal.record(registry.snapshot());
    const int origin = unit.zone;
    unit.zone = target;
    unit.morale = clampValue(unit.morale - cost, 0, MORALE_MAX);
    return {"OK MOVE id=" + unit.uid + " from=" + to_string(origin) + " zone=" + to_string(target)
            + " cost=" + to_string(cost) + " morale=" + to_string(unit.morale)};
}

vector<string> OperationEngine::strike(const vector<string> &args) {
    ready();
    const vector<Field> fields = parseFields(args, {"atk", "def"});
    Unit &attacker = registry.requireUnit(requireField(fields, "atk"));
    Unit &defender = registry.requireUnit(requireField(fields, "def"));
    if (attacker.side == defender.side) {
        throw EngineError("SIDE");
    }
    if (zoneGap(attacker.zone, defender.zone) > 1) {
        throw EngineError("RANGE");
    }
    if (attacker.morale < MOVE_MORALE_FLOOR) {
        throw EngineError("MORALE");
    }
    journal.record(registry.snapshot());
    const i64 multiplier = matchupMultiplier(attacker.cls, defender.cls);
    const i64 damage = (attacker.strength * multiplier) / 100 + attacker.morale / 10;
    const i64 counter = damage / COUNTER_DIVISOR;
    defender.strength = clampValue(defender.strength - damage, 0, STR_MAX);
    attacker.strength = clampValue(attacker.strength - counter, 0, STR_MAX);
    defender.morale = clampValue(defender.morale - 8, 0, MORALE_MAX);
    if (damage >= 25) {
        attacker.morale = clampValue(attacker.morale + 3, 0, MORALE_MAX);
    } else {
        attacker.morale = clampValue(attacker.morale - 3, 0, MORALE_MAX);
    }
    int killed = 0;
    if (defender.strength == 0) {
        defender.active = false;
        killed++;
    }
    if (attacker.strength == 0) {
        attacker.active = false;
        killed++;
    }
    return {"OK STRIKE atk=" + attacker.uid + " def=" + defender.uid + " dmg=" + to_string(damage)
            + " ctr=" + to_string(counter) + " dstr=" + to_string(defender.strength)
            + " astr=" + to_string(attacker.strength) + " killed=" + to_string(killed)};
}

vector<string> OperationEngine::advance(const vector<string> &args) {
    ready();
    if (!args.empty()) {
        throw EngineError("SYNTAX");
    }
    journal.record(registry.snapshot());
    registry.tick++;
    for (Unit &unit : registry.units) {
        if (!unit.active) {
            continue;
        }
        if (unit.strength < ADVANCE_LOW_STR) {
            unit.morale = clampValue(unit.morale - 1, 0, MORALE_MAX);
        } else {
            unit.morale = clampValue(unit.morale + 2, 0, MORALE_MAX);
        }
    }
    return {"OK ADVANCE tick=" + to_string(registry.tick) + " active=" + to_string(registry.activeCount())};
}

vector<string> OperationEngine::undo(const vector<string> &args) {
    ready();
    if (!args.empty()) {
        throw EngineError("SYNTAX");
    }
    Snapshot snap;
    if (!journal.pop(snap)) {
        throw EngineError("EMPTY");
    }
    registry.restore(snap);
    return {"OK UNDO revision=" + to_string(journal.depth()) + " tick=" + to_string(registry.tick)};
}

}  // namespace engine

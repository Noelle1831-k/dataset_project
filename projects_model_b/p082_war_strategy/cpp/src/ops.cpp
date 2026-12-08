#include "common.hpp"

using namespace std;

namespace engine {

string OperationEngine::init(const map<string, string> &args) {
    allowOnly(args, {});
    registry.clear();
    journal.clear();
    turn = 0;
    return "OK INIT turn=0 territories=0";
}

string OperationEngine::registerTerritory(
    const map<string, string> &args) {
    const Territory territory = buildTerritory(args);
    if (registry.has(territory.id)) {
        fail(Status::Duplicate, territory.id);
    }
    journal.capture(registry, turn);
    registry.add(territory);
    return "OK REGISTER id=" + territory.id + " owner=" + territory.owner
        + " terrain=" + territory.terrain + " turn=" + to_string(turn)
        + " total=" + to_string(registry.count());
}

string OperationEngine::mobilize(
    const map<string, string> &args) {
    allowOnly(args, {"id", "mode", "troops"});
    const string id = textArg(args, "id");
    const auto modeIt = args.find("mode");
    if (modeIt == args.end()) {
        fail(Status::BadArg, "missing mode");
    }
    const string mode = modeIt->second;
    Territory &territory = registry.require(id);
    if (mode == "train") {
        const i64 amount = requiredInt(args, "troops", 1, 100000);
        const i64 cost = amount * trainCost(territory.terrain);
        if (territory.gold < cost) {
            fail(Status::BadArg, "insufficient gold");
        }
        if (territory.troops + amount > 1000000) {
            fail(Status::BadRange, "troop cap");
        }
        journal.capture(registry, turn);
        territory.gold -= cost;
        territory.troops += amount;
        return "OK MOBILIZE id=" + id + " mode=train troops="
            + to_string(territory.troops) + " gold=" + to_string(territory.gold)
            + " cost=" + to_string(cost) + " turn=" + to_string(turn);
    }
    if (mode == "fortify") {
        allowOnly(args, {"id", "mode"});
        if (territory.fort >= 5) {
            fail(Status::BadArg, "fort cap");
        }
        const i64 cost = (territory.fort + 1) * 400;
        if (territory.gold < cost) {
            fail(Status::BadArg, "insufficient gold");
        }
        journal.capture(registry, turn);
        territory.fort += 1;
        territory.gold -= cost;
        return "OK MOBILIZE id=" + id + " mode=fortify fort="
            + to_string(territory.fort) + " gold=" + to_string(territory.gold)
            + " cost=" + to_string(cost) + " turn=" + to_string(turn);
    }
    if (mode == "develop") {
        allowOnly(args, {"id", "mode"});
        if (territory.develop >= 5) {
            fail(Status::BadArg, "develop cap");
        }
        const i64 cost = (territory.develop + 1) * 600;
        if (territory.gold < cost) {
            fail(Status::BadArg, "insufficient gold");
        }
        journal.capture(registry, turn);
        territory.develop += 1;
        territory.income += 150;
        territory.gold -= cost;
        return "OK MOBILIZE id=" + id + " mode=develop develop="
            + to_string(territory.develop) + " income="
            + to_string(territory.income) + " gold=" + to_string(territory.gold)
            + " cost=" + to_string(cost) + " turn=" + to_string(turn);
    }
    fail(Status::BadArg, "mode " + mode);
}

string OperationEngine::march(const map<string, string> &args) {
    allowOnly(args, {"from", "to", "troops"});
    const string sourceId = textArg(args, "from");
    const string targetId = textArg(args, "to");
    const i64 committed = requiredInt(args, "troops", 1, 1000000);
    if (sourceId == targetId) {
        fail(Status::BadArg, "same territory");
    }
    Territory &source = registry.require(sourceId);
    Territory &target = registry.require(targetId);
    if (source.owner == target.owner) {
        fail(Status::BadArg, "friendly territory");
    }
    if (committed > source.troops) {
        fail(Status::BadRange, "committed");
    }
    journal.capture(registry, turn);
    const i64 attackPower = committed * 100;
    const i64 defendPower = combatDefense(target) * defenseBp(target.terrain) / 10000;
    source.troops -= committed;
    string result;
    string tail;
    if (attackPower > defendPower) {
        const i64 losses = defendPower * committed / (attackPower + defendPower);
        const i64 survivors = committed - losses;
        target.owner = source.owner;
        target.troops = survivors;
        target.defense /= 2;
        target.fort = max<i64>(0, target.fort - 1);
        result = "WIN";
        tail = "survivors=" + to_string(survivors) + " captured=1";
    } else {
        const i64 defenderLoss = attackPower * target.troops
            / (defendPower + attackPower);
        target.troops = max<i64>(0, target.troops - defenderLoss);
        target.defense = max<i64>(0, target.defense - defenderLoss / 4);
        result = "REPEL";
        tail = "defender_loss=" + to_string(defenderLoss) + " captured=0";
    }
    turn += 1;
    applyIncome();
    return "OK MARCH result=" + result + " from=" + sourceId + " to="
        + targetId + " committed=" + to_string(committed) + " " + tail
        + " turn=" + to_string(turn);
}

Territory OperationEngine::inspect(
    const map<string, string> &args) {
    allowOnly(args, {"id"});
    return registry.require(textArg(args, "id"));
}

string OperationEngine::rollback(
    const map<string, string> &args) {
    allowOnly(args, {"n"});
    JournalFrame frame;
    if (!journal.undo(args, frame)) {
        fail(Status::NoHistory, "rollback");
    }
    registry.restore(frame.items);
    turn = frame.turn;
    return "OK ROLLBACK turn=" + to_string(turn) + " territories="
        + to_string(registry.count());
}

void OperationEngine::applyIncome() {
    for (Territory &territory : registry.items) {
        territory.gold = min<i64>(MAX_GOLD, territory.gold + territory.income);
    }
}

}  // namespace engine

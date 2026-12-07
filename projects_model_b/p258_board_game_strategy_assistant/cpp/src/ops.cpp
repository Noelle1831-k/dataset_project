#include "common.hpp"

using namespace std;

namespace engine {
namespace {
i64 distanceBetween(const Unit& left, const Unit& right) {
    i64 dx = left.x >= right.x ? left.x - right.x : right.x - left.x;
    i64 dy = left.y >= right.y ? left.y - right.y : right.y - left.y;
    return dx + dy;
}
}

OperationEngine::OperationEngine(Repository& repository, JournalLog& journal)
    : repo_(repository), journal_(journal) {}

vector<string> OperationEngine::initialize(const Fields& fields) {
    lex::requireFields(fields, {"name", "target"});
    string name = lex::parseToken(fields.at("name"));
    i64 target = lex::parseInt(fields.at("target"), dom::kTargetMin,
                               dom::kTargetMax);
    repo_.reset(name, target);
    journal_.clear();
    return {"OK INIT name=" + name + " target=" + to_string(target) +
            " units=0"};
}

vector<string> OperationEngine::deploy(const Fields& fields) {
    lex::requireFields(fields, {"id", "faction", "x", "y", "power", "supply"});
    if (!repo_.initialized()) {
        throw CliError{Status::BadArg, "NOT_INITIALIZED"};
    }
    string uid = lex::parseId(fields.at("id"));
    string factionText = fields.at("faction");
    if (factionText != "A" && factionText != "B") {
        throw CliError{Status::BadArg, "BAD_ARG"};
    }
    i64 x = lex::parseInt(fields.at("x"), dom::kBoardMin, dom::kBoardMax);
    i64 y = lex::parseInt(fields.at("y"), dom::kBoardMin, dom::kBoardMax);
    i64 power = lex::parseInt(fields.at("power"), dom::kPowerMin,
                              dom::kPowerMax);
    i64 supply = lex::parseInt(fields.at("supply"), dom::kSupplyMin,
                               dom::kSupplyMax);
    if (repo_.exists(uid)) {
        throw CliError{Status::BadArg, "DUPLICATE_ID"};
    }
    Unit unit = dom::makeUnit(uid, factionText[0], x, y, power, supply);
    journal_.record("DEPLOY", repo_.snapshot());
    repo_.add(unit);
    return {"OK DEPLOY id=" + uid + " faction=" + factionText +
            " x=" + to_string(x) + " y=" + to_string(y) +
            " power=" + to_string(power) + " supply=" + to_string(supply)};
}

vector<string> OperationEngine::move(const Fields& fields) {
    lex::requireFields(fields, {"id", "dx", "dy", "cost"});
    string uid = lex::parseId(fields.at("id"));
    Unit* unit = repo_.get(uid);
    if (unit == nullptr) {
        throw CliError{Status::BadArg, "NOT_FOUND"};
    }
    if (!dom::canAct(*unit)) {
        throw CliError{Status::BadArg, "UNIT_ROUTED"};
    }
    i64 dx = lex::parseInt(fields.at("dx"), -50, 50);
    i64 dy = lex::parseInt(fields.at("dy"), -50, 50);
    i64 cost = lex::parseInt(fields.at("cost"), 0, 1000);
    i64 nx = unit->x + dx;
    i64 ny = unit->y + dy;
    if (nx < dom::kBoardMin || nx > dom::kBoardMax ||
        ny < dom::kBoardMin || ny > dom::kBoardMax) {
        throw CliError{Status::BadArg, "BOUNDS"};
    }
    if (cost > unit->supply) {
        throw CliError{Status::BadArg, "INSUFFICIENT_SUPPLY"};
    }
    journal_.record("MOVE", repo_.snapshot());
    unit->x = nx;
    unit->y = ny;
    unit->supply -= cost;
    repo_.bumpMutations();
    vector<string> lines = {
        "OK MOVE id=" + uid + " x=" + to_string(nx) +
        " y=" + to_string(ny) + " supply=" + to_string(unit->supply)
    };
    if (unit->supply <= 10) {
        lines.push_back("ALERT type=LOW_SUPPLY id=" + uid +
                        " supply=" + to_string(unit->supply));
    }
    return lines;
}

vector<string> OperationEngine::engage(const Fields& fields) {
    lex::requireFields(fields, {"attacker", "defender"});
    string attackerId = lex::parseId(fields.at("attacker"));
    string defenderId = lex::parseId(fields.at("defender"));
    if (attackerId == defenderId) {
        throw CliError{Status::BadArg, "BAD_ARG"};
    }
    Unit* attacker = repo_.get(attackerId);
    Unit* defender = repo_.get(defenderId);
    if (attacker == nullptr || defender == nullptr) {
        throw CliError{Status::BadArg, "NOT_FOUND"};
    }
    if (!dom::canAct(*attacker) || !dom::canAct(*defender)) {
        throw CliError{Status::BadArg, "UNIT_ROUTED"};
    }
    i64 distance = distanceBetween(*attacker, *defender);
    i64 damage = max<i64>(1, (attacker->power * 100) / (100 + distance) +
                            attacker->supply / 25);
    i64 supplyCost = min<i64>(attacker->supply, 10 + attacker->power / 20);
    journal_.record("ENGAGE", repo_.snapshot());
    attacker->supply -= supplyCost;
    defender->power = max<i64>(0, defender->power - damage);
    defender->status = dom::statusForPower(defender->power);
    repo_.bumpMutations();
    vector<string> lines = {
        "OK ENGAGE attacker=" + attackerId + " defender=" + defenderId +
        " damage=" + to_string(damage) +
        " defender_power=" + to_string(defender->power) +
        " defender_status=" + dom::statusName(defender->status) +
        " attacker_supply=" + to_string(attacker->supply)
    };
    if (defender->status != UnitStatus::Active) {
        lines.push_back("ALERT type=ROUTED id=" + defenderId);
    }
    return lines;
}

vector<string> OperationEngine::rollback(const Fields& fields) {
    lex::requireFields(fields, {"steps"});
    i64 steps = lex::parseInt(fields.at("steps"), 1, 100);
    Snapshot image;
    if (!journal_.rewind(steps, image)) {
        throw CliError{Status::BadArg, "NOT_ENOUGH_HISTORY"};
    }
    repo_.restore(image);
    return {"OK ROLLBACK steps=" + to_string(steps) +
            " units=" + to_string(repo_.unitCount())};
}
}

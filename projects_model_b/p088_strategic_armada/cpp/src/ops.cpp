#include "common.hpp"
using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry &registry, Journal &journal) : registry_(registry), journal_(journal) {}
i64 OperationEngine::funds() const { return funds_; }
i64 OperationEngine::fuel() const { return fuel_; }
i64 OperationEngine::turn() const { return turn_; }

SavedState OperationEngine::capture() const {
    SavedState state;
    state.ships = registry_.export_ships();
    state.funds = funds_; state.fuel = fuel_; state.turn = turn_;
    return state;
}

void OperationEngine::restore(const SavedState &state) {
    registry_.import_snapshot(state.ships);
    funds_ = state.funds; fuel_ = state.fuel; turn_ = state.turn;
}

void OperationEngine::save(const string &label) {
    journal_.record(capture(), label);
}

vector<string> OperationEngine::register_ship(const vector<string> &args) {
    require_arity(args, 5);
    Ship ship = make_ship(args[0], args[1], parse_int(args[2], 0, 300),
                          parse_int(args[3], 0, 300), parse_int(args[4], 1, 80));
    i64 cost = registration_cost(ship.cls, ship.attack, ship.shield, ship.speed);
    if (cost > funds_) throw EngineError("FUNDS");
    save("REGISTER"); registry_.add(ship); funds_ -= cost; turn_ += 1;
    return {string("OK REGISTER ") + ship.ident + " " + to_string(funds_)};
}

vector<string> OperationEngine::upgrade_ship(const vector<string> &args) {
    require_arity(args, 3);
    string ident = parse_identifier(args[0]);
    Ship &ship = registry_.lookup(ident);
    if (ship.status == Status::Destroyed) throw EngineError("STATE");
    string stat = args[1];
    for (char &ch : stat) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    i64 delta = parse_int(args[2], 1, 99);
    i64 value = upgrade_value(ship, stat, delta);
    i64 cost = upgrade_cost(ship, stat, delta);
    if (cost > funds_) throw EngineError("FUNDS");
    save("UPGRADE");
    if (stat == "attack") ship.attack = value;
    else if (stat == "shield") ship.shield = value;
    else ship.speed = value;
    funds_ -= cost; turn_ += 1;
    return {string("OK UPGRADE ") + ident + " " + stat + " " + to_string(value) + " " + to_string(funds_)};
}

vector<string> OperationEngine::deploy_ship(const vector<string> &args) {
    require_arity(args, 3);
    Ship &ship = registry_.lookup(parse_identifier(args[0]));
    i64 sector = parse_int(args[1], 1, 12);
    i64 threat = parse_int(args[2], 0, 5);
    if (ship.status != Status::Ready) throw EngineError("STATE");
    i64 cost = ship.speed * 3 + threat * 10;
    if (cost > fuel_) throw EngineError("FUEL");
    save("DEPLOY");
    ship.status = Status::Deployed; ship.sector = sector; ship.threat = threat;
    fuel_ -= cost; turn_ += 1;
    return {string("OK DEPLOY ") + ship.ident + " " + to_string(sector) + " " + to_string(fuel_)};
}

vector<string> OperationEngine::engage(const vector<string> &args) {
    require_arity(args, 2);
    Ship &attacker = registry_.lookup(parse_identifier(args[0]));
    Ship &target = registry_.lookup(parse_identifier(args[1]));
    if (attacker.ident == target.ident || attacker.status != Status::Deployed ||
        target.status != Status::Deployed || attacker.sector != target.sector) {
        throw EngineError("STATE");
    }
    save("ENGAGE");
    i64 attack_score = attacker.attack * 100 + attacker.speed * 10 + attacker.threat * 50;
    i64 defense = target.shield * 70 + target.speed * 10 + class_factor(target.cls) * 20;
    i64 raw = attack_score - defense;
    i64 damage = raw <= 0 ? 1 : (raw + 99) / 100;
    i64 counter_raw = target.attack * 60 + target.speed * 10 - attacker.shield * 40;
    i64 counter = counter_raw <= 0 ? 0 : (counter_raw + 199) / 200;
    target.hull -= damage; attacker.hull -= counter;
    if (target.hull <= 0) {
        target.hull = 0; target.status = Status::Destroyed; target.sector = 0; target.threat = 0;
        funds_ += class_factor(target.cls) * 100;
    }
    if (attacker.hull <= 0) {
        attacker.hull = 0; attacker.status = Status::Destroyed; attacker.sector = 0; attacker.threat = 0;
    }
    if (target.status == Status::Destroyed) attacker.kills += 1;
    turn_ += 1;
    return {string("OK ENGAGE ") + attacker.ident + " " + target.ident + " dmg=" + to_string(damage) +
        " counter=" + to_string(counter) + " targetHull=" + to_string(target.hull) +
        " attackerHull=" + to_string(attacker.hull) + " funds=" + to_string(funds_)};
}

vector<string> OperationEngine::rollback(const vector<string> &args) {
    require_arity(args, 1);
    i64 steps = parse_int(args[0], 1, 20);
    if (journal_.size() == 0) throw EngineError("EMPTY");
    i64 actual = journal_.rewind(steps, [this](const SavedState &state) { restore(state); });
    return {string("OK ROLLBACK ") + to_string(actual) + " turn=" + to_string(turn_) +
        " ships=" + to_string(registry_.count())};
}

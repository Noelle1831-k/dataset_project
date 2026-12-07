#include "app.hpp"

void cmdInit(Armada &state, const std::vector<std::string> &args, std::vector<std::string> &out) {
    if (args.size() != 2) {
        out.push_back("ERR SYNTAX");
        return;
    }
    long long credits = 0;
    long long fuel = 0;
    if (!parseBounded(args[0], 0, MAX_CREDITS, credits)) {
        out.push_back("ERR RANGE");
        return;
    }
    if (!parseBounded(args[1], 0, MAX_FUEL, fuel)) {
        out.push_back("ERR RANGE");
        return;
    }
    resetArmada(state, credits, fuel);
    out.push_back("OK INIT ships=0 credits=" + std::to_string(state.credits) +
                  " fuel=" + std::to_string(state.fuel));
}

void cmdBuild(Armada &state, const std::vector<std::string> &args, std::vector<std::string> &out) {
    if (args.size() != 3) {
        out.push_back("ERR SYNTAX");
        return;
    }
    const std::string &sid = args[0];
    if (!validId(sid)) {
        out.push_back("ERR ARGS");
        return;
    }
    std::string cls;
    if (!parseClass(args[1], cls)) {
        out.push_back("ERR CLASS");
        return;
    }
    const ClassSpec *spec = classSpec(cls);
    if (spec == nullptr) {
        out.push_back("ERR CLASS");
        return;
    }
    int sector = 0;
    if (!parseSector(args[2], sector) || sector < 0) {
        out.push_back("ERR RANGE");
        return;
    }
    if (findShip(state, sid) != nullptr) {
        out.push_back("ERR DUPLICATE");
        return;
    }
    if (spec->cost > state.credits) {
        out.push_back("ERR CREDITS");
        return;
    }
    recordHistory(state, "BUILD");
    state.credits -= spec->cost;
    Ship ship;
    ship.sid = sid;
    ship.cls = cls;
    ship.power = spec->power;
    ship.hull = spec->hull;
    ship.sector = sector;
    addShip(state, ship);
    out.push_back("OK BUILD " + ship.sid + " " + ship.cls +
                  " power=" + std::to_string(ship.power) +
                  " hull=" + std::to_string(ship.hull) +
                  " sector=" + std::to_string(ship.sector) +
                  " credits=" + std::to_string(state.credits));
}

void cmdUpgrade(Armada &state, const std::vector<std::string> &args, std::vector<std::string> &out) {
    if (args.size() != 2) {
        out.push_back("ERR SYNTAX");
        return;
    }
    if (!validId(args[0])) {
        out.push_back("ERR ARGS");
        return;
    }
    long long points = 0;
    if (!parseBounded(args[1], 1, 10, points)) {
        out.push_back("ERR RANGE");
        return;
    }
    Ship *ship = findShip(state, args[0]);
    if (ship == nullptr) {
        out.push_back("ERR MISSING");
        return;
    }
    long long nextPower = ship->power + points * 3;
    if (nextPower > POWER_CAP) {
        out.push_back("ERR CAP");
        return;
    }
    long long cost = points * 40;
    if (cost > state.credits) {
        out.push_back("ERR CREDITS");
        return;
    }
    recordHistory(state, "UPGRADE");
    state.credits -= cost;
    ship->power = nextPower;
    ship->hull += points * 2;
    ship->upgrades += static_cast<int>(points);
    out.push_back("OK UPGRADE " + ship->sid +
                  " power=" + std::to_string(ship->power) +
                  " hull=" + std::to_string(ship->hull) +
                  " credits=" + std::to_string(state.credits));
}

void cmdMove(Armada &state, const std::vector<std::string> &args, std::vector<std::string> &out) {
    if (args.size() != 2) {
        out.push_back("ERR SYNTAX");
        return;
    }
    if (!validId(args[0])) {
        out.push_back("ERR ARGS");
        return;
    }
    int sector = 0;
    if (!parseSector(args[1], sector) || sector < 0) {
        out.push_back("ERR RANGE");
        return;
    }
    Ship *ship = findShip(state, args[0]);
    if (ship == nullptr) {
        out.push_back("ERR MISSING");
        return;
    }
    int distance = ship->sector - sector;
    if (distance < 0) {
        distance = -distance;
    }
    if (distance == 0) {
        out.push_back("ERR SAME");
        return;
    }
    const ClassSpec *spec = classSpec(ship->cls);
    long long cost = static_cast<long long>(distance) * spec->fuel;
    if (cost > state.fuel) {
        out.push_back("ERR FUEL");
        return;
    }
    recordHistory(state, "MOVE");
    state.fuel -= cost;
    ship->sector = sector;
    out.push_back("OK MOVE " + ship->sid +
                  " sector=" + std::to_string(ship->sector) +
                  " fuel=" + std::to_string(state.fuel));
}

void cmdEngage(Armada &state, const std::vector<std::string> &args, std::vector<std::string> &out) {
    if (args.size() != 2) {
        out.push_back("ERR SYNTAX");
        return;
    }
    if (!validId(args[0]) || !validId(args[1])) {
        out.push_back("ERR ARGS");
        return;
    }
    if (args[0] == args[1]) {
        out.push_back("ERR SELF");
        return;
    }
    Ship *attacker = findShip(state, args[0]);
    Ship *defender = findShip(state, args[1]);
    if (attacker == nullptr || defender == nullptr) {
        out.push_back("ERR MISSING");
        return;
    }
    if (attacker->sector != defender->sector) {
        out.push_back("ERR SECTOR");
        return;
    }
    recordHistory(state, "ENGAGE");
    long long damage = (attacker->power + static_cast<long long>(attacker->upgrades) * 3) / 2 + 1;
    long long counter = (defender->power + static_cast<long long>(defender->upgrades) * 2) / 2 + 1;
    attacker->hull -= counter;
    defender->hull -= damage;
    bool defenderDown = defender->hull <= 0;
    bool attackerDown = attacker->hull <= 0;
    long long bounty = 0;
    if (defenderDown) {
        bounty = defender->power * 2;
        state.destroyed += 1;
    }
    if (attackerDown) {
        state.destroyed += 1;
    }
    if (defenderDown) {
        removeShip(state, defender->sid);
    }
    if (attackerDown) {
        removeShip(state, attacker->sid);
    }
    state.credits += bounty;
    std::string status = "HIT";
    if (defenderDown && attackerDown) {
        status = "MUTUAL";
    } else if (defenderDown) {
        status = "WIN";
    } else if (attackerDown) {
        status = "LOSS";
    }
    out.push_back("OK ENGAGE dmg=" + std::to_string(damage) +
                  " counter=" + std::to_string(counter) + " status=" + status);
}

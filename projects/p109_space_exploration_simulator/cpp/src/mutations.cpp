#include "app.hpp"

namespace {

void finishTick(Game &game) {
    game.tick += 1;
    game.credits += totalIncome(game);
}

}  // namespace

string cmdBuild(Game &game, const vector<string> &tokens) {
    if (tokens.size() != 3) {
        return "ERR SYNTAX";
    }
    int sid = 0;
    if (!parseInt(tokens[1], 1, 100000, sid)) {
        return "ERR ARG";
    }
    int cls = classIndex(tokens[2]);
    if (cls < 0) {
        return "ERR CLASS";
    }
    if (findShip(game, sid) != nullptr) {
        return "ERR DUP";
    }
    const ShipClass *row = findShipClass(cls);
    if (game.credits < row->cost) {
        return "ERR CREDITS";
    }
    pushHistory(game);
    game.credits -= row->cost;
    Ship ship;
    ship.id = sid;
    ship.cls = cls;
    ship.hull = row->hull + techLevel(game, 3) * techCatalog()[2].bonus;
    game.ships.push_back(ship);
    finishTick(game);
    return "OK BUILD id=" + to_string(sid) + " class=" + row->name +
           " credits=" + to_string(game.credits);
}

string cmdResearch(Game &game, const vector<string> &tokens) {
    if (tokens.size() != 3) {
        return "ERR SYNTAX";
    }
    int tid = 0;
    int tier = 0;
    if (!parseInt(tokens[1], 1, 3, tid) || !parseInt(tokens[2], 1, 3, tier)) {
        return "ERR ARG";
    }
    if (tier != techLevel(game, tid) + 1) {
        return "ERR SEQ";
    }
    const Tech &row = techCatalog()[static_cast<size_t>(tid - 1)];
    long long cost = static_cast<long long>(row.cost) * tier;
    if (game.credits < cost) {
        return "ERR CREDITS";
    }
    pushHistory(game);
    game.credits -= cost;
    game.tech[tid] = tier;
    if (tid == 3) {
        for (size_t i = 0; i < game.ships.size(); ++i) {
            game.ships[i].hull += row.bonus;
        }
    }
    finishTick(game);
    return "OK RESEARCH tech=" + row.name + " level=" + to_string(tier) +
           " credits=" + to_string(game.credits);
}

string cmdColony(Game &game, const vector<string> &tokens) {
    if (tokens.size() != 4) {
        return "ERR SYNTAX";
    }
    int pid = 0;
    int sid = 0;
    int pop = 0;
    if (!parseInt(tokens[1], 1, 6, pid) || !parseInt(tokens[2], 1, 100000, sid) ||
        !parseInt(tokens[3], 1, 500, pop)) {
        return "ERR ARG";
    }
    const Planet *row = findPlanet(pid);
    if (row == nullptr) {
        return "ERR PLANET";
    }
    if (findShip(game, sid) == nullptr) {
        return "ERR NOENT";
    }
    if (findColony(game, pid) != nullptr) {
        return "ERR EXISTS";
    }
    long long fuelCost = row->dist + (pop + 9) / 10;
    long long supply = 40 + static_cast<long long>(pop) * 5;
    if (game.fuel < fuelCost) {
        return "ERR FUEL";
    }
    if (game.credits < supply) {
        return "ERR CREDITS";
    }
    pushHistory(game);
    game.fuel -= fuelCost;
    game.credits -= supply;
    Colony colony;
    colony.pid = pid;
    colony.sid = sid;
    colony.pop = pop;
    game.colonies.push_back(colony);
    finishTick(game);
    return "OK COLONY planet=" + row->name + " pid=" + to_string(pid) +
           " pop=" + to_string(pop) + " credits=" + to_string(game.credits) +
           " fuel=" + to_string(game.fuel);
}

string cmdRaid(Game &game, const vector<string> &tokens) {
    if (tokens.size() != 3) {
        return "ERR SYNTAX";
    }
    int pid = 0;
    int sid = 0;
    if (!parseInt(tokens[1], 1, 6, pid) || !parseInt(tokens[2], 1, 100000, sid)) {
        return "ERR ARG";
    }
    const Planet *row = findPlanet(pid);
    if (row == nullptr) {
        return "ERR PLANET";
    }
    if (findShip(game, sid) == nullptr) {
        return "ERR NOENT";
    }
    if (findColony(game, pid) != nullptr) {
        return "ERR EXISTS";
    }
    long long fuelCost = row->dist / 2 + 1;
    if (game.fuel < fuelCost) {
        return "ERR FUEL";
    }
    pushHistory(game);
    game.fuel -= fuelCost;
    Ship *ship = findShip(game, sid);
    int attack = shipPower(game, *ship);
    long long damage = 0;
    long long reward = 0;
    string result = "LOSE";
    if (attack >= row->def) {
        result = "WIN";
        reward = static_cast<long long>(row->yield) * 2;
        damage = row->def / 4;
        game.credits += reward;
    } else {
        damage = row->def - attack;
    }
    ship->hull -= static_cast<int>(damage);
    string status = "ALIVE";
    if (ship->hull <= 0) {
        for (size_t i = 0; i < game.ships.size(); ++i) {
            if (game.ships[i].id == sid) {
                game.ships.erase(game.ships.begin() + static_cast<long>(i));
                break;
            }
        }
        status = "DESTROYED";
    }
    finishTick(game);
    return "OK RAID planet=" + row->name + " result=" + result +
           " damage=" + to_string(damage) + " reward=" + to_string(reward) +
           " credits=" + to_string(game.credits) + " ship=" + status;
}

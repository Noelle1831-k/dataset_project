#include "app.hpp"

#include <algorithm>
#include <cstdlib>
#include <string>

using namespace std;

string initArena(World &state, const vector<string> &args) {
    expectArgs(args, 2);
    int width = parseBounded(args[0], MIN_DIM, MAX_DIM);
    int height = parseBounded(args[1], MIN_DIM, MAX_DIM);
    initializeWorld(state, width, height);
    return "OK INIT " + to_string(width) + " " + to_string(height);
}

string deploy(World &state, const vector<string> &args) {
    expectArgs(args, 5);
    requireReady(state);
    string id = args[0];
    if (!isIdToken(id)) {
        throw EngineError("ID");
    }
    string team = parseTeam(args[1]);
    int x = parseBounded(args[2], 0, state.w - 1);
    int y = parseBounded(args[3], 0, state.h - 1);
    string type = parseType(args[4]);
    if (findTank(state, id) != nullptr) {
        throw EngineError("ID");
    }
    if (state.tanks.size() >= static_cast<size_t>(MAX_TANKS)) {
        throw EngineError("FULL");
    }
    addTank(state, makeTank(id, team, x, y, type));
    return "OK DEPLOY " + id;
}

string drop(World &state, const vector<string> &args) {
    expectArgs(args, 4);
    requireReady(state);
    string id = args[0];
    if (!isIdToken(id)) {
        throw EngineError("ID");
    }
    int x = parseBounded(args[1], 0, state.w - 1);
    int y = parseBounded(args[2], 0, state.h - 1);
    string kind = parseKind(args[3]);
    if (findPower(state, id) != nullptr) {
        throw EngineError("ID");
    }
    if (state.powers.size() >= static_cast<size_t>(MAX_POWERS)) {
        throw EngineError("FULL");
    }
    Power power;
    power.id = id;
    power.x = x;
    power.y = y;
    power.kind = kind;
    addPower(state, power);
    return "OK DROP " + id;
}

string resolvePower(Tank &tank, const Power &power) {
    if (power.kind == "REP") {
        tank.hp = min(tank.maxhp, tank.hp + 25);
    } else if (power.kind == "AMMO") {
        tank.ammo = min(9, tank.ammo + 3);
    } else {
        tank.shield = min(3, tank.shield + 1);
    }
    return " PICK " + power.id + " " + power.kind;
}

string move(World &state, const vector<string> &args) {
    expectArgs(args, 3);
    requireReady(state);
    string id = args[0];
    if (!isIdToken(id)) {
        throw EngineError("ID");
    }
    int dx = parseBounded(args[1], -3, 3);
    int dy = parseBounded(args[2], -3, 3);
    if (dx == 0 && dy == 0) {
        throw EngineError("ARG");
    }
    Tank *tank = findTank(state, id);
    if (tank == nullptr) {
        throw EngineError("NOTFOUND");
    }
    int nx = tank->x + dx;
    int ny = tank->y + dy;
    if (nx < 0 || nx >= state.w || ny < 0 || ny >= state.h) {
        throw EngineError("BOUNDS");
    }
    if (tankAt(state, nx, ny, id) != nullptr) {
        throw EngineError("OCCUPIED");
    }
    tank->x = nx;
    tank->y = ny;
    string suffix = "";
    Power *power = powerAt(state, nx, ny);
    if (power != nullptr) {
        Power picked = *power;
        removePower(state, picked.id);
        suffix = resolvePower(*tank, picked);
    }
    return "OK MOVE " + id + " " + to_string(nx) + " " + to_string(ny) + suffix;
}

string fire(World &state, const vector<string> &args) {
    expectArgs(args, 2);
    requireReady(state);
    string shooterId = args[0];
    string targetId = args[1];
    if (!isIdToken(shooterId) || !isIdToken(targetId)) {
        throw EngineError("ID");
    }
    Tank *shooter = findTank(state, shooterId);
    Tank *target = findTank(state, targetId);
    if (shooter == nullptr || target == nullptr) {
        throw EngineError("NOTFOUND");
    }
    if (shooterId == targetId) {
        throw EngineError("SELF");
    }
    if (shooter->team == target->team) {
        throw EngineError("FRIENDLY");
    }
    if (shooter->ammo <= 0) {
        throw EngineError("AMMO");
    }
    int distance = abs(shooter->x - target->x) + abs(shooter->y - target->y);
    if (distance > shooter->range) {
        throw EngineError("RANGE");
    }
    shooter->ammo -= 1;
    int residual = shooter->attack;
    if (target->shield > 0) {
        target->shield -= 1;
        residual -= min(residual, 6);
    }
    int damage = max(0, residual - target->armor);
    int applied = min(damage, target->hp);
    target->hp -= applied;
    shooter->damage += applied;
    int index = teamIndex(shooter->team);
    state.teamDamage[index] += applied;
    string message = "OK FIRE " + shooterId + " " + targetId + " " + to_string(applied);
    if (target->hp <= 0) {
        state.destroyed += 1;
        state.teamKills[index] += 1;
        shooter->kills += 1;
        removeTank(state, targetId);
        message += " DESTROYED";
    }
    return message;
}

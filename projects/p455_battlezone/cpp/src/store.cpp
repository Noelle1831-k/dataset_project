#include "app.hpp"

using namespace std;

World newWorld() {
    World state;
    state.w = 0;
    state.h = 0;
    state.initialized = false;
    state.destroyed = 0;
    state.teamKills[0] = 0;
    state.teamKills[1] = 0;
    state.teamDamage[0] = 0;
    state.teamDamage[1] = 0;
    return state;
}

void initializeWorld(World &state, int width, int height) {
    state = newWorld();
    state.w = width;
    state.h = height;
    state.initialized = true;
}

void requireReady(const World &state) {
    if (!state.initialized) {
        throw EngineError("INIT");
    }
}

int teamIndex(const string &team) {
    return team == "A" ? 0 : 1;
}

Tank makeTank(const string &id, const string &team, int x, int y,
              const string &type) {
    Tank tank;
    tank.id = id;
    tank.team = team;
    tank.type = type;
    tank.x = x;
    tank.y = y;
    tank.shield = 0;
    tank.kills = 0;
    tank.damage = 0;
    if (type == "LT") {
        tank.maxhp = 60;
        tank.attack = 16;
        tank.armor = 2;
        tank.range = 6;
        tank.ammo = 4;
    } else if (type == "MT") {
        tank.maxhp = 80;
        tank.attack = 20;
        tank.armor = 4;
        tank.range = 5;
        tank.ammo = 3;
    } else {
        tank.maxhp = 100;
        tank.attack = 26;
        tank.armor = 7;
        tank.range = 3;
        tank.ammo = 2;
    }
    tank.hp = tank.maxhp;
    return tank;
}

void addTank(World &state, const Tank &tank) {
    state.tanks.push_back(tank);
}

Tank *findTank(World &state, const string &id) {
    for (size_t i = 0; i < state.tanks.size(); i += 1) {
        if (state.tanks[i].id == id) {
            return &state.tanks[i];
        }
    }
    return nullptr;
}

void removeTank(World &state, const string &id) {
    for (size_t i = 0; i < state.tanks.size(); i += 1) {
        if (state.tanks[i].id == id) {
            state.tanks.erase(state.tanks.begin() + static_cast<long>(i));
            return;
        }
    }
}

void addPower(World &state, const Power &power) {
    state.powers.push_back(power);
}

Power *findPower(World &state, const string &id) {
    for (size_t i = 0; i < state.powers.size(); i += 1) {
        if (state.powers[i].id == id) {
            return &state.powers[i];
        }
    }
    return nullptr;
}

void removePower(World &state, const string &id) {
    for (size_t i = 0; i < state.powers.size(); i += 1) {
        if (state.powers[i].id == id) {
            state.powers.erase(state.powers.begin() + static_cast<long>(i));
            return;
        }
    }
}

Tank *tankAt(World &state, int x, int y, const string &ignoreId) {
    for (size_t i = 0; i < state.tanks.size(); i += 1) {
        Tank &tank = state.tanks[i];
        if (tank.id != ignoreId && tank.x == x && tank.y == y) {
            return &tank;
        }
    }
    return nullptr;
}

Power *powerAt(World &state, int x, int y) {
    for (size_t i = 0; i < state.powers.size(); i += 1) {
        Power &power = state.powers[i];
        if (power.x == x && power.y == y) {
            return &power;
        }
    }
    return nullptr;
}

int teamAlive(const World &state, const string &team) {
    int count = 0;
    for (size_t i = 0; i < state.tanks.size(); i += 1) {
        if (state.tanks[i].team == team) {
            count += 1;
        }
    }
    return count;
}

int teamHpTotal(const World &state) {
    int total = 0;
    for (size_t i = 0; i < state.tanks.size(); i += 1) {
        total += state.tanks[i].hp;
    }
    return total;
}

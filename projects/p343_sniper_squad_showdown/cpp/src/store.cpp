#include "app.hpp"

namespace store {

State newState() {
    State state;
    state.mission = "";
    state.status = "IDLE";
    state.difficulty = 0;
    state.tickLimit = 0;
    state.tick = 0;
    state.alert = 0;
    return state;
}

Sniper makeSniper(const std::string &sid, int skill, const std::string &rifle, int x, int y) {
    Sniper rec;
    rec.id = sid;
    rec.rifle = rifle;
    rec.target = "";
    rec.approach = "";
    rec.status = "READY";
    rec.skill = skill;
    rec.x = x;
    rec.y = y;
    rec.ammo = 5 + skill / 20;
    rec.kills = 0;
    rec.misses = 0;
    rec.score = 0;
    rec.prep = 0;
    rec.prep0 = 0;
    rec.planned = false;
    return rec;
}

Target makeTarget(const std::string &tid, int x, int y, int value, int armor) {
    Target rec;
    rec.id = tid;
    rec.state = "ACTIVE";
    rec.x = x;
    rec.y = y;
    rec.value = value;
    rec.armor = armor;
    return rec;
}

Sniper *findSniper(State &state, const std::string &sid) {
    for (std::size_t i = 0; i < state.snipers.size(); i += 1) {
        if (state.snipers[i].id == sid) {
            return &state.snipers[i];
        }
    }
    return NULL;
}

Target *findTarget(State &state, const std::string &tid) {
    for (std::size_t i = 0; i < state.targets.size(); i += 1) {
        if (state.targets[i].id == tid) {
            return &state.targets[i];
        }
    }
    return NULL;
}

bool addSniper(State &state, const Sniper &record) {
    if (static_cast<int>(state.snipers.size()) >= MAX_SNIPERS) {
        return false;
    }
    state.snipers.push_back(record);
    return true;
}

bool addTarget(State &state, const Target &record) {
    if (static_cast<int>(state.targets.size()) >= MAX_TARGETS) {
        return false;
    }
    state.targets.push_back(record);
    return true;
}

int countTargets(const State &state, const std::string &wanted) {
    int total = 0;
    for (std::size_t i = 0; i < state.targets.size(); i += 1) {
        if (state.targets[i].state == wanted) {
            total += 1;
        }
    }
    return total;
}

int riflePrep(const std::string &rifle) {
    if (rifle == "AWM") {
        return 3;
    }
    if (rifle == "SR25") {
        return 1;
    }
    return 2;
}

int rifleAcc(const std::string &rifle) {
    if (rifle == "AWM") {
        return 18;
    }
    if (rifle == "SR25") {
        return 4;
    }
    return 10;
}

}

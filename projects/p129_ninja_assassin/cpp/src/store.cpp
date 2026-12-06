#include "app.hpp"
using namespace std;

Mission createMission(int tiles, int energy) {
    Mission m;
    m.tiles = tiles;
    m.max_energy = energy;
    m.energy = energy;
    m.pos = 0;
    m.noise = 0;
    m.combo = 0;
    m.kills = 0;
    m.score = 0;
    m.targets.clear();
    m.index.clear();
    return m;
}

bool findTarget(const Mission &mission, const string &tid, int &slot) {
    map<string, int>::const_iterator it = mission.index.find(tid);
    if (it == mission.index.end()) {
        return false;
    }
    slot = it->second;
    return true;
}

void addTarget(Mission &mission, const Target &target) {
    mission.index[target.tid] = (int)mission.targets.size();
    mission.targets.push_back(target);
}

vector<Target> aliveTargets(const Mission &mission) {
    vector<Target> rows;
    for (size_t i = 0; i < mission.targets.size(); i += 1) {
        if (mission.targets[i].alive) {
            rows.push_back(mission.targets[i]);
        }
    }
    return rows;
}

vector<Target> deadTargets(const Mission &mission) {
    vector<Target> rows;
    for (size_t i = 0; i < mission.targets.size(); i += 1) {
        if (!mission.targets[i].alive) {
            rows.push_back(mission.targets[i]);
        }
    }
    return rows;
}

int targetValue(const Mission &mission, const Target &target) {
    return target.pri * 100 + target.armor * 2 + (mission.tiles - target.pos);
}

Snapshot snapshot(const Mission &mission) {
    Snapshot snap;
    snap.energy = mission.energy;
    snap.pos = mission.pos;
    snap.noise = mission.noise;
    snap.combo = mission.combo;
    snap.kills = mission.kills;
    snap.score = mission.score;
    snap.rows.clear();
    for (size_t i = 0; i < mission.targets.size(); i += 1) {
        snap.rows.push_back(mission.targets[i]);
    }
    return snap;
}

void restore(Mission &mission, const Snapshot &snap) {
    mission.energy = snap.energy;
    mission.pos = snap.pos;
    mission.noise = snap.noise;
    mission.combo = snap.combo;
    mission.kills = snap.kills;
    mission.score = snap.score;
    mission.targets.clear();
    mission.index.clear();
    for (size_t i = 0; i < snap.rows.size(); i += 1) {
        addTarget(mission, snap.rows[i]);
    }
}

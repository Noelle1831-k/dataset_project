#include "app.hpp"
using namespace std;

MutationResult spawnTarget(Mission &mission, const string &tid, int pos, int pri, int armor) {
    MutationResult res;
    res.ok = false;
    int slot = 0;
    if (findTarget(mission, tid, slot)) {
        res.err = "ERR DUP_ID";
        return res;
    }
    if (pos < 0 || pos > mission.tiles) {
        res.err = "ERR BOUNDS";
        return res;
    }
    if (pri < 1 || pri > MAX_PRI || armor < 0 || armor > MAX_ARMOR) {
        res.err = "ERR RANGE";
        return res;
    }
    Target t;
    t.tid = tid;
    t.pos = pos;
    t.pri = pri;
    t.armor = armor;
    t.alive = true;
    addTarget(mission, t);
    res.ok = true;
    res.line = "OK SPAWN id=" + tid + " pos=" + to_string(pos) + " pri=" + to_string(pri) +
               " armor=" + to_string(armor) + " total=" + to_string((int)mission.targets.size());
    return res;
}

MutationResult advance(Mission &mission, int steps, bool silent) {
    MutationResult res;
    res.ok = false;
    if (steps == 0) {
        res.err = "ERR RANGE";
        return res;
    }
    int dist = steps > 0 ? steps : -steps;
    int targetPos = mission.pos + steps;
    if (targetPos < 0 || targetPos > mission.tiles) {
        res.err = "ERR BOUNDS";
        return res;
    }
    int cost = silent ? dist * 2 : dist;
    if (cost > mission.energy) {
        res.err = "ERR NO_ENERGY";
        return res;
    }
    mission.energy -= cost;
    mission.pos = targetPos;
    if (silent) {
        mission.combo += 1;
    } else {
        mission.noise += dist;
        mission.combo = 0;
    }
    string verb = silent ? "SNEAK" : "MOVE";
    res.ok = true;
    res.line = "OK " + verb + " pos=" + to_string(mission.pos) + " energy=" +
               to_string(mission.energy) + " noise=" + to_string(mission.noise);
    return res;
}

MutationResult strike(Mission &mission, const string &tid) {
    MutationResult res;
    res.ok = false;
    int slot = 0;
    if (!findTarget(mission, tid, slot)) {
        res.err = "ERR NO_TARGET";
        return res;
    }
    Target &t = mission.targets[(size_t)slot];
    if (!t.alive) {
        res.err = "ERR DEAD";
        return res;
    }
    int dist = mission.pos - t.pos;
    if (dist < 0) {
        dist = -dist;
    }
    if (dist > MAX_REACH) {
        res.err = "ERR OUT_OF_REACH";
        return res;
    }
    int cost = 1 + t.armor / 10;
    if (cost > mission.energy) {
        res.err = "ERR NO_ENERGY";
        return res;
    }
    mission.energy -= cost;
    mission.noise += t.pri;
    mission.combo += 1;
    t.alive = false;
    mission.kills += 1;
    int gained = targetValue(mission, t) + mission.combo * 10;
    mission.score += gained;
    res.ok = true;
    res.line = "OK STRIKE id=" + tid + " score=" + to_string(gained) + " combo=" +
               to_string(mission.combo) + " total=" + to_string(mission.score) + " energy=" +
               to_string(mission.energy) + " noise=" + to_string(mission.noise);
    return res;
}

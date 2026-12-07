#include "app.hpp"

using namespace std;

vector<string> handleAdd(World &world, const vector<string> &tokens) {
    vector<long long> args;
    if (!parseArgs(tokens, 5, args)) {
        return err("ARGS");
    }
    long long monsterId = args[0];
    long long zone = args[1];
    long long threat = args[2];
    long long hp = args[3];
    long long reward = args[4];
    if (!inRange(monsterId, 1, MAX_ID)) {
        return err("RANGE");
    }
    if (!inRange(zone, 1, 9) || !inRange(threat, 1, 5)) {
        return err("RANGE");
    }
    if (!inRange(hp, 1, 100000) || !inRange(reward, 0, MAX_ID)) {
        return err("RANGE");
    }
    if (findMonster(world, static_cast<int>(monsterId)) != NULL) {
        return err("DUP");
    }
    if (static_cast<int>(world.roster.size()) >= world.capacity) {
        return err("FULL");
    }

    record(world);
    Monster mon;
    mon.id = static_cast<int>(monsterId);
    mon.zone = static_cast<int>(zone);
    mon.threat = static_cast<int>(threat);
    mon.hp = static_cast<int>(hp);
    mon.reward = static_cast<int>(reward);
    mon.status = STATUS_ACTIVE;
    mon.tracked = 0;
    world.roster.push_back(mon);
    return vector<string>(1, "OK ADD " + to_string(monsterId));
}

vector<string> handleTrack(World &world, const vector<string> &tokens) {
    vector<long long> args;
    if (!parseArgs(tokens, 1, args)) {
        return err("ARGS");
    }
    Monster *mon = findMonster(world, static_cast<int>(args[0]));
    if (mon == NULL) {
        return err("NOT_FOUND");
    }
    if (mon->status != STATUS_ACTIVE) {
        return err("STATE");
    }

    record(world);
    mon->tracked += 1;
    world.tracks += 1;
    return vector<string>(1, "OK TRACK " + to_string(args[0]) + " " + to_string(mon->tracked));
}

vector<string> handleStrike(World &world, const vector<string> &tokens) {
    vector<long long> args;
    if (!parseArgs(tokens, 2, args)) {
        return err("ARGS");
    }
    long long monsterId = args[0];
    long long damage = args[1];
    if (!inRange(damage, 1, 100000)) {
        return err("RANGE");
    }
    Monster *mon = findMonster(world, static_cast<int>(monsterId));
    if (mon == NULL) {
        return err("NOT_FOUND");
    }
    if (mon->status != STATUS_ACTIVE) {
        return err("STATE");
    }

    record(world);
    long long applied = damage;
    if (applied > mon->hp) {
        applied = mon->hp;
    }
    mon->hp -= static_cast<int>(applied);
    world.totalDamage += applied;

    if (mon->hp <= 0) {
        mon->hp = 0;
        mon->status = STATUS_HUNTED;
        world.hunted += 1;
        long long bounty = static_cast<long long>(mon->reward) + mon->threat * 100LL;
        world.totalReward += bounty;
        return vector<string>(1, "HIT " + to_string(monsterId) + " 0 " + to_string(bounty));
    }
    return vector<string>(1, "HIT " + to_string(monsterId) + " " + to_string(mon->hp) + " 0");
}

vector<string> handleEscape(World &world, const vector<string> &tokens) {
    vector<long long> args;
    if (!parseArgs(tokens, 1, args)) {
        return err("ARGS");
    }
    Monster *mon = findMonster(world, static_cast<int>(args[0]));
    if (mon == NULL) {
        return err("NOT_FOUND");
    }
    if (mon->status != STATUS_ACTIVE) {
        return err("STATE");
    }

    record(world);
    removeMonster(world, static_cast<int>(args[0]));
    world.escaped += 1;
    return vector<string>(1, "OK ESCAPE " + to_string(args[0]));
}

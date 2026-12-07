#include "app.hpp"

static void applyHit(Fighter &attacker, Fighter &target, long long dmg,
                     long long &applied, long long &gain, bool &killed) {
    long long before = target.hp;
    target.hp = before - dmg;
    if (target.hp < 0) {
        target.hp = 0;
    }
    applied = before - target.hp;
    gain = applied * 10;
    killed = false;
    if (target.hp == 0 && target.alive) {
        target.alive = false;
        attacker.kills += 1;
        gain += 500;
        killed = true;
    }
    attacker.score += gain;
}

std::string cmdInit(World &world, long long seed, long long count) {
    if (!inRange(seed, 0, 1000000000) || !inRange(count, 1, 64)) {
        return "ERR RANGE";
    }
    long long state = seed;
    world.clear();
    world.add(Fighter("p1", 120, 18, 4));
    long long index = 1;
    while (index <= count) {
        state = (state * 1103 + 12345) % 1000003;
        long long hp = 40 + state % 41;
        state = (state * 1103 + 12345) % 1000003;
        long long atk = 8 + state % 10;
        state = (state * 1103 + 12345) % 1000003;
        long long defense = state % 5;
        world.add(Fighter("e" + std::to_string(index), hp, atk, defense));
        index += 1;
    }
    return "OK INIT " + std::to_string(count);
}

std::string cmdAdd(World &world, const std::string &fid, long long hp,
                   long long atk, long long defense) {
    if (!validId(fid)) {
        return "ERR ID";
    }
    if (!inRange(hp, 1, 100000) || !inRange(atk, 1, 100000)) {
        return "ERR RANGE";
    }
    if (!inRange(defense, 0, 100000)) {
        return "ERR RANGE";
    }
    if (world.find(fid) != nullptr) {
        return "ERR ID";
    }
    if (static_cast<long long>(world.fighters.size()) >= MAX_FIGHTERS) {
        return "ERR FULL";
    }
    pushSnapshot(world);
    world.add(Fighter(fid, hp, atk, defense));
    return "OK ADD " + fid;
}

std::string cmdAct(World &world, const std::string &attackerId,
                   const std::string &targetId, const std::string &weapon) {
    const std::map<std::string, Weapon> &table = weapons();
    std::map<std::string, Weapon>::const_iterator entry = table.find(weapon);
    if (entry == table.end()) {
        return "ERR WEAPON";
    }
    Fighter *attacker = world.find(attackerId);
    Fighter *target = world.find(targetId);
    if (attacker == nullptr || target == nullptr) {
        return "ERR ID";
    }
    if (attackerId == targetId) {
        return "ERR SAME";
    }
    if (!attacker->alive || !target->alive) {
        return "ERR DEAD";
    }
    long long raw = attacker->atk * entry->second.mult / 10000;
    long long dmg = raw - target->defense;
    if (dmg < 1) {
        dmg = 1;
    }
    long long cost = entry->second.cost;
    if (attacker->energy < cost) {
        return "ERR ENERGY";
    }
    pushSnapshot(world);
    attacker->energy -= cost;
    long long applied = 0;
    long long gain = 0;
    bool killed = false;
    applyHit(*attacker, *target, dmg, applied, gain, killed);
    if (killed && attacker->fid == "p1") {
        world.points += 12;
    }
    return "OK ACT " + std::to_string(applied) + " " + std::to_string(target->hp) +
           " " + std::to_string(gain);
}

std::string cmdStep(World &world, long long ticks) {
    if (!inRange(ticks, 1, 200)) {
        return "ERR RANGE";
    }
    pushSnapshot(world);
    Fighter *player = world.find("p1");
    long long tick = 0;
    while (tick < ticks) {
        for (std::size_t index = 0; index < world.fighters.size(); index += 1) {
            Fighter &fighter = world.fighters[index];
            if (fighter.alive) {
                fighter.energy += 15;
                if (fighter.energy > 100) {
                    fighter.energy = 100;
                }
            }
        }
        if (player == nullptr || !player->alive) {
            tick += 1;
            continue;
        }
        for (std::size_t index = 0; index < world.fighters.size(); index += 1) {
            Fighter &fighter = world.fighters[index];
            if (fighter.fid == "p1" || !fighter.alive) {
                continue;
            }
            if (fighter.energy < 10) {
                continue;
            }
            fighter.energy -= 10;
            long long dmg = fighter.atk - player->defense;
            if (dmg < 1) {
                dmg = 1;
            }
            long long applied = 0;
            long long gain = 0;
            bool killed = false;
            applyHit(fighter, *player, dmg, applied, gain, killed);
            if (killed) {
                break;
            }
        }
        tick += 1;
    }
    long long hp = player == nullptr ? 0 : player->hp;
    return "OK STEP " + std::to_string(ticks) + " " + std::to_string(hp);
}

std::string cmdUnlock(World &world, const std::string &weapon) {
    const std::map<std::string, Weapon> &table = weapons();
    std::map<std::string, Weapon>::const_iterator entry = table.find(weapon);
    if (entry == table.end()) {
        return "ERR WEAPON";
    }
    if (world.owns(weapon)) {
        return "ERR OWNED";
    }
    if (world.points < entry->second.unlock) {
        return "ERR POINTS";
    }
    pushSnapshot(world);
    world.points -= entry->second.unlock;
    world.unlock(weapon);
    return "OK UNLOCK " + weapon + " " + std::to_string(world.points);
}

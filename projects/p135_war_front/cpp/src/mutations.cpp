#include "app.hpp"

std::string recruit(World &world, int n) {
    if (!in_range(n, 1, 10000)) {
        return "ERR RANGE";
    }
    int costGold = n * 5;
    int costSupply = n * 2;
    if (costGold > world.gold) {
        return "ERR GOLD";
    }
    if (costSupply > world.supply) {
        return "ERR SUPPLY";
    }
    record(world);
    world.gold -= costGold;
    world.supply -= costSupply;
    world.reserve += n;
    return "OK RECRUIT " + std::to_string(n) + " " + std::to_string(world.reserve)
        + " " + std::to_string(world.gold) + " " + std::to_string(world.supply);
}

std::string deploy(World &world, int sid, int troops) {
    if (!in_range(sid, 1, SECTOR_COUNT)) {
        return "ERR SECTOR";
    }
    Sector *sec = sector_at(world, sid);
    if (sec == nullptr) {
        return "ERR SECTOR";
    }
    if (!in_range(troops, 1, 10000)) {
        return "ERR RANGE";
    }
    if (troops > world.reserve) {
        return "ERR RESERVE";
    }
    record(world);
    sec->own += troops;
    world.reserve -= troops;
    return "OK DEPLOY " + std::to_string(sid) + " " + std::to_string(troops)
        + " " + std::to_string(sec->own) + " " + std::to_string(world.reserve);
}

void resolve_sector(Sector &sec) {
    if (sec.own <= 0) {
        if (sec.enemy > 0) {
            sec.enemy = clamp_int(sec.enemy + 4, 0, MAX_ENEMY);
        }
        return;
    }
    if (sec.enemy <= 0) {
        return;
    }
    int lossOwn = (sec.enemy + 3) / 4;
    int lossEnemy = (sec.own * 2 + 2) / 3;
    if (lossOwn > sec.own) {
        lossOwn = sec.own;
    }
    if (lossEnemy > sec.enemy) {
        lossEnemy = sec.enemy;
    }
    sec.own -= lossOwn;
    sec.enemy -= lossEnemy;
}

void apply_upkeep(World &world) {
    int need = (total_own(world) + 9) / 10;
    if (need > world.supply) {
        world.supply = 0;
        for (Sector &sec : world.sectors) {
            if (sec.own > 0) {
                sec.own -= 1;
            }
        }
        return;
    }
    world.supply -= need;
}

std::string step(World &world) {
    if (world.turn >= world.turnLimit) {
        return "ERR NO_TURNS";
    }
    record(world);
    world.turn += 1;
    for (Sector &sec : world.sectors) {
        resolve_sector(sec);
    }
    apply_upkeep(world);
    int controlled = controlled_count(world);
    world.gold = clamp_int(world.gold + controlled * 15, 0, MAX_GOLD);
    return "OK STEP " + std::to_string(world.turn) + " " + std::to_string(controlled)
        + " " + std::to_string(world.reserve) + " " + std::to_string(world.gold)
        + " " + std::to_string(world.supply) + " " + std::to_string(total_own(world));
}

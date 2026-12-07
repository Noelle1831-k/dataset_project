#include "app.hpp"

static bool intArg(const std::string &tok, int low, int high, int &value,
                   std::string &err) {
    long long parsed = 0;
    if (!parseInteger(tok, parsed)) {
        err = "ERR ARG_TYPE";
        return false;
    }
    if (parsed < low || parsed > high) {
        err = "ERR ARG_RANGE";
        return false;
    }
    value = static_cast<int>(parsed);
    err.clear();
    return true;
}

std::string cmdInit(App &app, const std::vector<std::string> &args) {
    if (args.size() != 4) {
        return "ERR ARG_COUNT";
    }
    int hp = 0;
    int ammo = 0;
    int armor = 0;
    std::string err;
    if (!intArg(args[0], 1, MAX_HP, hp, err)) {
        return err;
    }
    if (!intArg(args[1], 1, MAX_AMMO, ammo, err)) {
        return err;
    }
    if (!intArg(args[2], 0, MAX_ARMOR, armor, err)) {
        return err;
    }
    std::string weapon = tokenUpper(args[3]);
    if (findWeapon(weapon) == nullptr) {
        return "ERR ARG_TYPE";
    }
    app.init = true;
    app.hp = hp;
    app.maxHp = hp;
    app.ammo = ammo;
    app.ammoCap = ammo;
    app.armor = armor;
    app.weapon = weapon;
    app.cover = 0;
    app.tick = 0;
    app.score = 0;
    app.kills = 0;
    app.shots = 0;
    app.status = "ACTIVE";
    app.enemies.clear();
    app.history.clear();
    return "OK INIT hp=" + std::to_string(hp) + " ammo=" + std::to_string(ammo) +
           " armor=" + std::to_string(armor) + " weapon=" + weapon;
}

std::string cmdSpawn(App &app, const std::vector<std::string> &args) {
    if (args.size() != 4) {
        return "ERR ARG_COUNT";
    }
    if (!validId(args[0])) {
        return "ERR BAD_ID";
    }
    std::string etype = tokenUpper(args[1]);
    if (findType(etype) == nullptr) {
        return "ERR ARG_TYPE";
    }
    int hp = 0;
    int threat = 0;
    std::string err;
    if (!intArg(args[2], 1, MAX_ENEMY_HP, hp, err)) {
        return err;
    }
    if (!intArg(args[3], 0, MAX_THREAT, threat, err)) {
        return err;
    }
    if (findEnemy(app, args[0]) != nullptr) {
        return "ERR DUP_ID";
    }
    if (!canSpawn(app)) {
        return "ERR CAPACITY";
    }
    pushHistory(app, "SPAWN");
    Enemy enemy;
    enemy.id = args[0];
    enemy.etype = etype;
    enemy.hp = hp;
    enemy.maxHp = hp;
    enemy.threat = threat;
    enemy.alive = true;
    enemy.spawned = app.tick;
    enemy.order = static_cast<int>(app.enemies.size());
    app.enemies.push_back(enemy);
    return "OK SPAWN id=" + enemy.id + " type=" + etype + " hp=" +
           std::to_string(hp) + " threat=" + std::to_string(threat) +
           " active=" + std::to_string(aliveCount(app));
}

std::string cmdEngage(App &app, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR ARG_COUNT";
    }
    if (!validId(args[0])) {
        return "ERR BAD_ID";
    }
    if (app.status != "ACTIVE") {
        return "ERR AGENT_DOWN";
    }
    int index = findIndex(app, args[0]);
    if (index < 0) {
        return "ERR NO_TARGET";
    }
    if (!app.enemies[index].alive) {
        return "ERR DEAD_TARGET";
    }
    const WeaponInfo *weapon = findWeapon(app.weapon);
    if (weapon == nullptr) {
        return "ERR ARG_TYPE";
    }
    if (app.ammo < weapon->cost) {
        return "ERR NO_AMMO";
    }
    pushHistory(app, "ENGAGE");
    const TypeInfo *info = findType(app.enemies[index].etype);
    int damage = weapon->power + info->weak;
    app.ammo -= weapon->cost;
    app.shots += 1;
    app.score += damage / 5;
    app.enemies[index].hp -= damage;
    int killed = 0;
    if (app.enemies[index].hp <= 0) {
        app.enemies[index].hp = 0;
        app.enemies[index].alive = false;
        killed = 1;
        app.kills += 1;
        app.score += info->reward;
    }
    return "OK ENGAGE id=" + app.enemies[index].id + " dmg=" +
           std::to_string(damage) + " hp=" + std::to_string(app.enemies[index].hp) +
           " killed=" + std::to_string(killed) + " score=" +
           std::to_string(app.score) + " ammo=" + std::to_string(app.ammo);
}

std::string cmdCover(App &app, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR ARG_COUNT";
    }
    if (app.status != "ACTIVE") {
        return "ERR AGENT_DOWN";
    }
    std::string stance = tokenUpper(args[0]);
    int value = 0;
    if (stance == "ON") {
        value = 1;
    } else if (stance == "OFF") {
        value = 0;
    } else if (stance == "TOGGLE") {
        value = 1 - app.cover;
    } else {
        return "ERR BAD_STANCE";
    }
    pushHistory(app, "COVER");
    app.cover = value;
    return "OK COVER cover=" + std::to_string(value);
}

std::string cmdStep(App &app, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR ARG_COUNT";
    }
    int ticks = 0;
    std::string err;
    if (!intArg(args[0], 1, MAX_TICKS, ticks, err)) {
        return err;
    }
    if (app.status != "ACTIVE") {
        return "ERR AGENT_DOWN";
    }
    pushHistory(app, "STEP");
    int done = 0;
    while (done < ticks) {
        app.tick += 1;
        done += 1;
        if (app.cover == 1 && app.ammo < app.ammoCap) {
            app.ammo += 1;
        }
        int raw = totalThreat(app);
        if (app.cover == 1) {
            raw = (raw * 6) / 10;
        }
        int absorbed = app.armor;
        if (absorbed > raw) {
            absorbed = raw;
        }
        app.armor -= absorbed;
        app.hp -= raw - absorbed;
        if (app.hp <= 0) {
            app.hp = 0;
            app.status = "DOWN";
            break;
        }
    }
    return "OK STEP ticks=" + std::to_string(done) + " hp=" +
           std::to_string(app.hp) + " armor=" + std::to_string(app.armor) +
           " ammo=" + std::to_string(app.ammo) + " tick=" +
           std::to_string(app.tick) + " status=" + app.status;
}

std::string cmdDespawn(App &app, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR ARG_COUNT";
    }
    if (!validId(args[0])) {
        return "ERR BAD_ID";
    }
    if (findEnemy(app, args[0]) == nullptr) {
        return "ERR NO_TARGET";
    }
    pushHistory(app, "DESPAWN");
    int index = findIndex(app, args[0]);
    app.enemies.erase(app.enemies.begin() + index);
    return "OK DESPAWN id=" + args[0] + " active=" +
           std::to_string(aliveCount(app));
}

#include "app.hpp"

Outcome spawnEnemy(Game &game, const std::vector<std::string> &args) {
    if (args.size() != 4) {
        return failure("ARG");
    }
    if (game.hp <= 0) {
        return failure("DEAD");
    }
    const std::string &eid = args[0];
    const std::string &etype = args[1];
    if (!validId(eid)) {
        return failure("ARG");
    }
    if (!isKnownType(etype)) {
        return failure("TYPE");
    }
    long long hp = 0;
    long long atk = 0;
    if (!parseInteger(args[2], hp)) {
        return failure("ARG");
    }
    if (!inRange(hp, 1, 10000)) {
        return failure("RANGE");
    }
    if (!parseInteger(args[3], atk)) {
        return failure("ARG");
    }
    if (!inRange(atk, 0, 1000)) {
        return failure("RANGE");
    }
    if (findIndex(game, eid) >= 0) {
        return failure("ID");
    }
    if (static_cast<int>(game.enemies.size()) >= MAX_ENEMIES) {
        return failure("FULL");
    }
    Enemy unit;
    unit.eid = eid;
    unit.etype = etype;
    unit.hp = hp;
    unit.maxHp = hp;
    unit.atk = atk;
    unit.wave = game.wave;
    addEnemy(game, unit);
    std::ostringstream out;
    out << "OK SPAWN id=" << eid << " wave=" << game.wave
        << " hp=" << hp << " atk=" << atk;
    std::vector<std::string> rows;
    rows.push_back(out.str());
    return success(rows);
}

Outcome strikeEnemy(Game &game, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return failure("ARG");
    }
    if (game.hp <= 0) {
        return failure("DEAD");
    }
    const std::string &eid = args[0];
    if (!validId(eid)) {
        return failure("ARG");
    }
    long long power = 0;
    if (!parseInteger(args[1], power)) {
        return failure("ARG");
    }
    if (!inRange(power, 1, 10000)) {
        return failure("RANGE");
    }
    Enemy *enemy = findEnemy(game, eid);
    if (enemy == NULL) {
        return failure("NOTFOUND");
    }
    long long dmg = power + game.atk;
    enemy->hp = enemy->hp - dmg;
    long long killed = 0;
    long long left = enemy->hp;
    if (enemy->hp <= 0) {
        killed = 1;
        left = 0;
        long long bounty = typeBase(enemy->etype) + enemy->maxHp / 5;
        game.score = game.score + bounty;
        game.coins = game.coins + bounty;
        removeEnemyAt(game, findIndex(game, eid));
    } else {
        game.hp = game.hp - enemy->atk;
        if (game.hp < 0) {
            game.hp = 0;
        }
    }
    std::ostringstream out;
    out << "OK STRIKE id=" << eid << " dmg=" << dmg << " left=" << left
        << " killed=" << killed << " hp=" << game.hp
        << " score=" << game.score << " coins=" << game.coins;
    std::vector<std::string> rows;
    rows.push_back(out.str());
    return success(rows);
}

Outcome upgradeWeapon(Game &game, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return failure("ARG");
    }
    if (game.hp <= 0) {
        return failure("DEAD");
    }
    const std::string &weapon = args[0];
    int slot = weaponIndex(weapon);
    if (slot < 0) {
        return failure("WEAPON");
    }
    long long level = 0;
    if (!parseInteger(args[1], level)) {
        return failure("ARG");
    }
    if (!inRange(level, 1, MAX_LEVEL)) {
        return failure("RANGE");
    }
    long long current = game.weapons[slot];
    if (level != current + 1) {
        return failure("LEVEL");
    }
    long long cost = 40 * level;
    if (game.coins < cost) {
        return failure("COINS");
    }
    game.coins = game.coins - cost;
    game.weapons[slot] = level;
    game.atk = game.atk + 3;
    std::ostringstream out;
    out << "OK UPGRADE weapon=" << weapon << " level=" << level
        << " atk=" << game.atk << " coins=" << game.coins;
    std::vector<std::string> rows;
    rows.push_back(out.str());
    return success(rows);
}

Outcome advanceWave(Game &game, const std::vector<std::string> &args) {
    if (!args.empty()) {
        return failure("ARG");
    }
    if (game.hp <= 0) {
        return failure("DEAD");
    }
    if (game.wave >= game.maxWaves) {
        return failure("MAXWAVE");
    }
    long long engaged = static_cast<long long>(game.enemies.size());
    long long dmg = 0;
    for (size_t i = 0; i < game.enemies.size(); ++i) {
        dmg = dmg + game.enemies[i].atk;
    }
    game.hp = game.hp - dmg;
    if (game.hp < 0) {
        game.hp = 0;
    }
    game.wave = game.wave + 1;
    std::ostringstream out;
    out << "OK WAVE wave=" << game.wave << " engaged=" << engaged
        << " dmg=" << dmg << " hp=" << game.hp
        << " score=" << game.score << " coins=" << game.coins;
    std::vector<std::string> rows;
    rows.push_back(out.str());
    return success(rows);
}

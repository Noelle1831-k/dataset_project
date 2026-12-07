#include "app.hpp"

static bool listingBefore(const Enemy &left, const Enemy &right) {
    if (left.hp != right.hp) {
        return left.hp > right.hp;
    }
    return left.eid < right.eid;
}

std::vector<Enemy> collectEnemies(const Game &game, long long wave) {
    std::vector<Enemy> selected;
    for (size_t i = 0; i < game.enemies.size(); ++i) {
        if (wave <= 0 || game.enemies[i].wave == wave) {
            selected.push_back(game.enemies[i]);
        }
    }
    return selected;
}

void orderForListing(std::vector<Enemy> &units) {
    std::sort(units.begin(), units.end(), listingBefore);
}

Outcome listEnemies(const Game &game, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return failure("ARG");
    }
    const std::string &scope = args[0];
    long long wave = 0;
    if (scope != "ALL") {
        if (!parseInteger(scope, wave)) {
            return failure("ARG");
        }
        if (!inRange(wave, 1, game.maxWaves)) {
            return failure("RANGE");
        }
    }
    std::vector<Enemy> chosen = collectEnemies(game, wave);
    orderForListing(chosen);
    std::vector<std::string> rows;
    std::ostringstream header;
    header << "OK LIST scope=" << scope << " count=" << chosen.size();
    rows.push_back(header.str());
    for (size_t i = 0; i < chosen.size(); ++i) {
        std::ostringstream line;
        line << "ENEMY id=" << chosen[i].eid << " type=" << chosen[i].etype
             << " hp=" << chosen[i].hp << " max_hp=" << chosen[i].maxHp
             << " atk=" << chosen[i].atk << " wave=" << chosen[i].wave;
        rows.push_back(line.str());
    }
    return success(rows);
}

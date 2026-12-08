#include "common.hpp"

using namespace std;

namespace engine {

const array<string, 4> ASSETS = {"farm", "barracks", "market", "wall"};

i64 Kingdom::score() const {
    i64 build = 0;
    for (i64 level : assets) {
        build += level;
    }
    return gold + grain + troops * 3 + build * 50 + static_cast<i64>(held.size()) * 120;
}

int Kingdom::holdings() const {
    return static_cast<int>(held.size());
}

Kingdom make_kingdom(const string &kid, const string &house, i64 gold, i64 grain) {
    Kingdom kingdom;
    kingdom.kid = kid;
    kingdom.house = house;
    kingdom.gold = gold;
    kingdom.grain = grain;
    kingdom.assets.fill(0);
    if (kingdom.gold < 0 || kingdom.grain < 0 || kingdom.troops < 0) {
        throw EngineError("RANGE");
    }
    return kingdom;
}

i64 develop_cost(i64 level) {
    return (level + 1) * 40;
}

pair<i64, i64> recruit_cost(i64 troops) {
    return make_pair(troops * 3, troops * 2);
}

i64 march_power(i64 sent, i64 barracks, i64 wall) {
    return sent * 4 + barracks * 30 + wall * 20;
}

i64 garrison_for(int index) {
    return 300 + static_cast<i64>(index) * 25;
}

pair<int, string> parse_territory(const string &text) {
    if (text.size() < 2 || (text[0] != 'T' && text[0] != 't')) {
        throw EngineError("RANGE");
    }
    string body = text.substr(1);
    for (char ch : body) {
        if (ch < '0' || ch > '9') {
            throw EngineError("RANGE");
        }
    }
    if (body.size() > 1 && body[0] == '0') {
        throw EngineError("RANGE");
    }
    i64 index = 0;
    for (char ch : body) {
        index = index * 10 + static_cast<i64>(ch - '0');
        if (index > MAX_TERRITORY) {
            throw EngineError("RANGE");
        }
    }
    if (index < 1) {
        throw EngineError("RANGE");
    }
    return make_pair(static_cast<int>(index), "T" + to_string(index));
}

int asset_index(const string &name) {
    for (size_t slot = 0; slot < ASSETS.size(); slot += 1) {
        if (ASSETS[slot] == name) {
            return static_cast<int>(slot);
        }
    }
    throw EngineError("NOT_FOUND");
}

}  // namespace engine

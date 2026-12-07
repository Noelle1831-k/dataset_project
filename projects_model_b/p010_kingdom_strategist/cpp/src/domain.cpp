#include "common.hpp"

namespace engine {

bool valid_word(const std::string& value) {
    if (value.empty() || value.size() > 31) {
        return false;
    }
    for (const char ch : value) {
        const unsigned char byte = static_cast<unsigned char>(ch);
        if (!std::isalnum(byte) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool is_sector(const std::string& value) {
    return value == "farm" || value == "mine" || value == "barracks" ||
           value == "walls";
}

std::optional<TerrainBonus> terrain_bonus(const std::string& terrain) {
    if (terrain == "PLAINS") {
        return TerrainBonus{2, 1};
    }
    if (terrain == "FOREST") {
        return TerrainBonus{0, 3};
    }
    if (terrain == "HILLS") {
        return TerrainBonus{1, 4};
    }
    if (terrain == "COAST") {
        return TerrainBonus{3, 0};
    }
    return std::nullopt;
}

std::optional<Kingdom> make_kingdom(const std::string& kid, const std::string& name,
                                    const std::string& terrain, i64 grain,
                                    i64 gold, i64 troops) {
    if (!valid_word(kid) || !valid_word(name) || !terrain_bonus(terrain).has_value() ||
        grain < 0 || gold < 0 || troops <= 0) {
        return std::nullopt;
    }
    Kingdom kingdom;
    kingdom.kid = kid;
    kingdom.name = name;
    kingdom.terrain = terrain;
    kingdom.grain = grain;
    kingdom.gold = gold;
    kingdom.troops = troops;
    return kingdom;
}

i64 kingdom_score(const Kingdom& kingdom) {
    const i64 levels = kingdom.farm + kingdom.mine + kingdom.barracks + kingdom.walls;
    return kingdom.grain / 10 + kingdom.gold / 5 + kingdom.troops * 2 + levels * 15 +
           kingdom.wins * 40 - kingdom.losses * 15 + kingdom.morale / 2;
}

}  // namespace engine

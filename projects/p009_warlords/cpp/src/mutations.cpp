#include "app.hpp"

namespace mutations {

static CommandResult reject(const std::string &code) {
    CommandResult result;
    result.ok = false;
    result.data = code;
    return result;
}

static CommandResult accept(const std::string &message) {
    CommandResult result;
    result.ok = true;
    result.data = message;
    return result;
}

CommandResult add_command(World &world, const std::vector<std::string> &tokens) {
    if (tokens.size() != 7) {
        return reject("ARGS");
    }
    int province_id = 0;
    if (!parser::parse_positive(tokens[1], province_id)) {
        return reject("ID");
    }
    const std::string &name = tokens[2];
    const std::string &owner = tokens[3];
    const std::string &terrain = tokens[4];
    int troops = 0;
    int gold = 0;
    bool troops_ok = parser::parse_amount(tokens[5], troops);
    bool gold_ok = parser::parse_amount(tokens[6], gold);
    if (!parser::is_ident(name)) {
        return reject("NAME");
    }
    if (!parser::is_ident(owner)) {
        return reject("OWNER");
    }
    if (!parser::is_terrain(terrain)) {
        return reject("TERRAIN");
    }
    if (!troops_ok || troops > store::terrain_capacity(terrain)) {
        return reject("TROOPS");
    }
    if (!gold_ok) {
        return reject("GOLD");
    }
    if (store::get_province(world, province_id) != NULL) {
        return reject("DUP_ID");
    }
    if (store::province_count(world) >= store::MAX_PROVINCES) {
        return reject("CAPACITY");
    }
    history::record(world);
    store::add_record(world, province_id, name, owner, terrain, troops, gold);
    return accept("ADD " + std::to_string(province_id));
}

static Province *find_target(World &world, const std::vector<std::string> &tokens,
                             CommandResult &error) {
    if (tokens.size() != 3) {
        error = reject("ARGS");
        return NULL;
    }
    int province_id = 0;
    if (!parser::parse_positive(tokens[1], province_id)) {
        error = reject("ID");
        return NULL;
    }
    Province *province = store::get_province(world, province_id);
    if (province == NULL) {
        error = reject("ID_NOT_FOUND");
        return NULL;
    }
    return province;
}

CommandResult build_command(World &world, const std::vector<std::string> &tokens) {
    CommandResult error;
    Province *province = find_target(world, tokens, error);
    if (province == NULL) {
        return error;
    }
    int requested = 0;
    if (!parser::parse_positive(tokens[2], requested)) {
        return reject("TROOPS");
    }
    int room = store::terrain_capacity(province->terrain) - province->troops;
    if (room <= 0) {
        return reject("NO_CAPACITY");
    }
    int affordable = province->gold / 3;
    int recruited = requested;
    if (room < recruited) {
        recruited = room;
    }
    if (affordable < recruited) {
        recruited = affordable;
    }
    if (recruited <= 0) {
        return reject("NO_GOLD");
    }
    int cost = recruited * 3;
    history::record(world);
    province->troops += recruited;
    province->gold -= cost;
    return accept("BUILD " + std::to_string(province->id) + " " +
                  std::to_string(recruited) + " " + std::to_string(cost) + " " +
                  std::to_string(province->troops) + " " +
                  std::to_string(province->gold));
}

static void combat_power(const Province &source, const Province &target,
                         int sent, int &attack, int &defense) {
    attack = sent * 2 + store::terrain_attack(source.terrain);
    defense = target.troops + store::terrain_defense(target.terrain);
}

CommandResult raid_command(World &world, const std::vector<std::string> &tokens) {
    if (tokens.size() != 4) {
        return reject("ARGS");
    }
    int source_id = 0;
    int target_id = 0;
    int sent = 0;
    bool source_ok = parser::parse_positive(tokens[1], source_id);
    bool target_ok = parser::parse_positive(tokens[2], target_id);
    bool sent_ok = parser::parse_positive(tokens[3], sent);
    if (!source_ok || !target_ok) {
        return reject("ID");
    }
    if (!sent_ok) {
        return reject("TROOPS");
    }
    if (source_id == target_id) {
        return reject("SAME_OWNER");
    }
    Province *source = store::get_province(world, source_id);
    Province *target = store::get_province(world, target_id);
    if (source == NULL || target == NULL) {
        return reject("ID_NOT_FOUND");
    }
    if (source->owner == target->owner) {
        return reject("SAME_OWNER");
    }
    if (sent > source->troops) {
        return reject("TROOPS");
    }
    int attack = 0;
    int defense = 0;
    combat_power(*source, *target, sent, attack, defense);
    history::record(world);
    source->troops -= sent;
    std::string result = "lose";
    int captured = 0;
    int loot = 0;
    if (attack > defense) {
        int losses = defense / 3 + 1;
        int survivors = sent - losses;
        if (survivors < 0) {
            survivors = 0;
        }
        loot = target->gold;
        target->owner = source->owner;
        target->troops = survivors;
        target->gold = 0;
        result = "win";
        captured = 1;
    } else {
        int losses = attack / 2;
        target->troops -= losses;
        if (target->troops < 0) {
            target->troops = 0;
        }
    }
    return accept("RAID " + std::to_string(source_id) + " " +
                  std::to_string(target_id) + " " + result + " " +
                  std::to_string(captured) + " " + std::to_string(loot));
}

}

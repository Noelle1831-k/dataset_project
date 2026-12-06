#include "app.hpp"

namespace store {

World new_world() {
    World world;
    return world;
}

void clear_world(World &world) {
    world.provinces.clear();
}

World copy_world(const World &world) {
    World copy;
    for (size_t i = 0; i < world.provinces.size(); i += 1) {
        copy.provinces.push_back(world.provinces[i]);
    }
    return copy;
}

int find_index(const World &world, int province_id) {
    for (size_t i = 0; i < world.provinces.size(); i += 1) {
        if (world.provinces[i].id == province_id) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

Province *get_province(World &world, int province_id) {
    int index = find_index(world, province_id);
    if (index < 0) {
        return NULL;
    }
    return &world.provinces[static_cast<size_t>(index)];
}

int province_count(const World &world) {
    return static_cast<int>(world.provinces.size());
}

void add_record(World &world, int province_id, const std::string &name,
                const std::string &owner, const std::string &terrain,
                int troops, int gold) {
    Province province;
    province.id = province_id;
    province.name = name;
    province.owner = owner;
    province.terrain = terrain;
    province.troops = troops;
    province.gold = gold;
    world.provinces.push_back(province);
}

int terrain_capacity(const std::string &terrain) {
    if (terrain == "plains") {
        return 5000;
    } else if (terrain == "hills") {
        return 4000;
    } else if (terrain == "forest") {
        return 4500;
    }
    return 8000;
}

int terrain_defense(const std::string &terrain) {
    if (terrain == "plains") {
        return 20;
    } else if (terrain == "forest") {
        return 80;
    } else if (terrain == "hills") {
        return 120;
    }
    return 200;
}

int terrain_attack(const std::string &terrain) {
    if (terrain == "plains") {
        return 30;
    } else if (terrain == "forest") {
        return 10;
    } else if (terrain == "hills") {
        return 5;
    }
    return 40;
}

int score_bonus(const std::string &terrain) {
    if (terrain == "plains") {
        return 0;
    } else if (terrain == "forest") {
        return 25;
    } else if (terrain == "hills") {
        return 50;
    }
    return 100;
}

}

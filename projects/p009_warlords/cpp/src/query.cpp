#include "app.hpp"
#include <algorithm>

namespace query {

std::vector<Province *> filter_provinces(World &world, const std::string &owner,
                                        bool has_owner, const std::string &terrain,
                                        bool has_terrain) {
    std::vector<Province *> rows;
    for (size_t i = 0; i < world.provinces.size(); i += 1) {
        Province &province = world.provinces[i];
        if (has_owner && province.owner != owner) {
            continue;
        }
        if (has_terrain && province.terrain != terrain) {
            continue;
        }
        rows.push_back(&province);
    }
    std::sort(rows.begin(), rows.end(), [](Province *left, Province *right) {
        return left->id < right->id;
    });
    return rows;
}

std::string format_province(const Province &province) {
    return "PROV " + std::to_string(province.id) + " " + province.name + " " +
           province.owner + " " + province.terrain + " " +
           std::to_string(province.troops) + " " +
           std::to_string(province.gold) + " " +
           std::to_string(ranking::score(province));
}

QueryResult query_command(World &world, const std::vector<std::string> &tokens) {
    QueryResult result;
    if (tokens.size() < 2 || tokens.size() > 3) {
        result.ok = false;
        result.lines.push_back("ERR ARGS");
        return result;
    }
    const std::string &owner = tokens[1];
    if (!parser::is_ident(owner)) {
        result.ok = false;
        result.lines.push_back("ERR OWNER");
        return result;
    }
    std::string terrain;
    bool has_terrain = false;
    if (tokens.size() == 3) {
        terrain = tokens[2];
        if (!parser::is_terrain(terrain)) {
            result.ok = false;
            result.lines.push_back("ERR TERRAIN");
            return result;
        }
        has_terrain = true;
    }
    std::vector<Province *> rows = filter_provinces(world, owner, true, terrain,
                                                    has_terrain);
    for (size_t i = 0; i < rows.size(); i += 1) {
        result.lines.push_back(format_province(*rows[i]));
    }
    result.lines.push_back("COUNT " + std::to_string(rows.size()));
    result.ok = true;
    return result;
}

int count_by_owner(World &world, const std::string &owner) {
    int total = 0;
    for (size_t i = 0; i < world.provinces.size(); i += 1) {
        if (world.provinces[i].owner == owner) {
            total += 1;
        }
    }
    return total;
}

Province *strongest_owned(World &world, const std::string &owner) {
    std::vector<Province *> rows = filter_provinces(world, owner, true, "", false);
    Province *best = NULL;
    for (size_t i = 0; i < rows.size(); i += 1) {
        if (best == NULL || ranking::score(*rows[i]) > ranking::score(*best)) {
            best = rows[i];
        }
    }
    return best;
}

}

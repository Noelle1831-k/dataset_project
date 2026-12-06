#include "app.hpp"
#include <algorithm>

namespace ranking {

int score(const Province &province) {
    return province.troops * 10 + province.gold +
           store::score_bonus(province.terrain);
}

std::vector<Province *> rank_provinces(World &world, int limit,
                                      const std::string &owner, bool has_owner) {
    std::vector<Province *> rows;
    for (size_t i = 0; i < world.provinces.size(); i += 1) {
        Province &province = world.provinces[i];
        if (has_owner && province.owner != owner) {
            continue;
        }
        rows.push_back(&province);
    }
    std::sort(rows.begin(), rows.end(), [](Province *left, Province *right) {
        int left_score = score(*left);
        int right_score = score(*right);
        if (left_score != right_score) {
            return left_score > right_score;
        }
        return left->id < right->id;
    });
    if (limit < static_cast<int>(rows.size())) {
        rows.resize(static_cast<size_t>(limit));
    }
    return rows;
}

QueryResult rank_command(World &world, const std::vector<std::string> &tokens) {
    QueryResult result;
    if (tokens.size() < 2 || tokens.size() > 3) {
        result.ok = false;
        result.lines.push_back("ERR ARGS");
        return result;
    }
    int limit = 0;
    if (!parser::parse_positive(tokens[1], limit)) {
        result.ok = false;
        result.lines.push_back("ERR TROOPS");
        return result;
    }
    std::string owner;
    bool has_owner = false;
    if (tokens.size() == 3) {
        owner = tokens[2];
        if (!parser::is_ident(owner)) {
            result.ok = false;
            result.lines.push_back("ERR OWNER");
            return result;
        }
        has_owner = true;
    }
    std::vector<Province *> rows = rank_provinces(world, limit, owner, has_owner);
    int position = 1;
    for (size_t i = 0; i < rows.size(); i += 1) {
        result.lines.push_back("RANK " + std::to_string(position) + " " +
                               std::to_string(rows[i]->id) + " " +
                               std::to_string(score(*rows[i])));
        position += 1;
    }
    result.lines.push_back(analytics::stats_line(world, owner, has_owner));
    result.ok = true;
    return result;
}

}

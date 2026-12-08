#include "common.hpp"

using namespace std;
using namespace engine;

static bool known_filter_key(const string &key) {
    return key == "minopacity" || key == "maxopacity" ||
           key == "minposition" || key == "maxposition" ||
           key == "direction" || key == "color";
}

FilterQuery engine::srch_parse_filters(const vector<string> &tokens) {
    FilterQuery query;
    map<string, string> seen;
    for (const string &token : tokens) {
        pair<string, string> pair = lex_pair(token);
        const string &key = pair.first;
        const string &value = pair.second;
        if (!known_filter_key(key)) {
            throw Failure("BAD_KEY");
        }
        if (seen.find(key) != seen.end()) {
            throw Failure("DUP_KEY");
        }
        seen[key] = value;
        if (key == "direction") {
            query.direction = lex_direction(value);
            query.has_direction = true;
        } else if (key == "color") {
            query.color = lex_color(value);
            query.has_color = true;
        } else {
            i64 number = lex_int(value, 0, 10000);
            if (key == "minopacity") query.min_opacity = number;
            if (key == "maxopacity") query.max_opacity = number;
            if (key == "minposition") query.min_position = number;
            if (key == "maxposition") query.max_position = number;
        }
    }
    if (query.min_opacity > query.max_opacity ||
        query.min_position > query.max_position) {
        throw Failure("RANGE");
    }
    return query;
}

bool engine::srch_matches(const Entity &entity, const FilterQuery &query) {
    if (entity.opacity < query.min_opacity ||
        entity.opacity > query.max_opacity) return false;
    if (entity.position < query.min_position ||
        entity.position > query.max_position) return false;
    if (query.has_direction && entity.direction != query.direction) return false;
    if (query.has_color && entity.color != query.color) return false;
    return true;
}

vector<Entity> engine::srch_filter(const vector<Entity> &entities,
                                   const vector<string> &tokens) {
    FilterQuery query = srch_parse_filters(tokens);
    vector<Entity> chosen;
    for (const Entity &entity : entities) {
        if (srch_matches(entity, query)) chosen.push_back(entity);
    }
    sort(chosen.begin(), chosen.end(), [](const Entity &left, const Entity &right) {
        if (left.position != right.position) return left.position < right.position;
        if (left.opacity != right.opacity) return left.opacity > right.opacity;
        return left.ident < right.ident;
    });
    return chosen;
}

vector<Entity> engine::srch_leaderboard(const vector<Entity> &entities,
                                        i64 amount) {
    vector<Entity> ranked = entities;
    sort(ranked.begin(), ranked.end(), [](const Entity &left, const Entity &right) {
        i64 left_strength = dom_strength(left);
        i64 right_strength = dom_strength(right);
        if (left_strength != right_strength) return left_strength > right_strength;
        if (left.opacity != right.opacity) return left.opacity > right.opacity;
        return left.ident < right.ident;
    });
    if (amount < static_cast<i64>(ranked.size())) {
        ranked.resize(static_cast<std::size_t>(amount));
    }
    return ranked;
}

string engine::srch_ids(const vector<Entity> &entities) {
    if (entities.empty()) return "-";
    string result;
    for (std::size_t index = 0; index < entities.size(); ++index) {
        if (index > 0) result.push_back(',');
        result += entities[index].ident;
    }
    return result;
}

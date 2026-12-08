#include "common.hpp"

using namespace std;
using namespace engine;

Entity engine::dom_build(const string &ident, const string &color,
                         i64 opacity, i64 position, const string &direction) {
    Entity entity;
    entity.ident = lex_id(ident);
    entity.color = lex_color(color);
    entity.direction = lex_direction(direction);
    if (opacity < 0 || opacity > 10000 || position < 0 || position > 10000) {
        throw Failure("RANGE");
    }
    entity.opacity = opacity;
    entity.position = position;
    return entity;
}

i64 engine::dom_strength(const Entity &entity) {
    return (entity.opacity * (entity.position + 10000)) / 20000;
}

Entity engine::dom_with_changes(const Entity &entity, const Changes &changes) {
    string color = entity.color;
    string direction = entity.direction;
    i64 opacity = entity.opacity;
    i64 position = entity.position;
    auto color_it = changes.find("color");
    if (color_it != changes.end()) {
        color = color_it->second;
    }
    auto opacity_it = changes.find("opacity");
    if (opacity_it != changes.end()) {
        opacity = lex_int(opacity_it->second, 0, 10000);
    }
    auto position_it = changes.find("position");
    if (position_it != changes.end()) {
        position = lex_int(position_it->second, 0, 10000);
    }
    auto direction_it = changes.find("direction");
    if (direction_it != changes.end()) {
        direction = direction_it->second;
    }
    return dom_build(entity.ident, color, opacity, position, direction);
}

bool engine::dom_same(const Entity &left, const Entity &right) {
    return left.ident == right.ident && left.color == right.color &&
           left.opacity == right.opacity && left.position == right.position &&
           left.direction == right.direction;
}

i64 engine::dom_direction_rank(const string &direction) {
    if (direction == "horizontal") return 0;
    if (direction == "vertical") return 1;
    if (direction == "diagonal") return 2;
    return 3;
}

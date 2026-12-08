#include "common.hpp"

using namespace std;
using namespace engine;

Entity engine::build_entity(const string &ident, int width, int height,
                            const string &title, const string &style,
                            const string &filter_name) {
    Entity entity;
    entity.ident = ident;
    entity.width = width;
    entity.height = height;
    entity.title = title;
    entity.style = style;
    entity.filter_name = filter_name;
    entity.state = "DRAFT";
    return entity;
}

i64 engine::score_for(int width, int height, const string &title,
                      const string &style, const string &filter_name) {
    i64 area = static_cast<i64>(width) * static_cast<i64>(height);
    i64 resolution = min<i64>(6000, area / 200);
    i64 aspect = static_cast<i64>(width) * 10000 / static_cast<i64>(height);
    i64 deviation = llabs(aspect - 17778);
    i64 aspect_points = max<i64>(0, 3000 - deviation / 2);
    i64 title_points = min<i64>(1200, static_cast<i64>(title.size()) * 50);
    int style_bonus = 200;
    if (style == "BOLD") {
        style_bonus = 500;
    } else if (style == "VIVID") {
        style_bonus = 300;
    }
    int filter_bonus = 0;
    if (filter_name == "WARM") {
        filter_bonus = 150;
    } else if (filter_name == "COOL") {
        filter_bonus = 200;
    } else if (filter_name == "MONO") {
        filter_bonus = 100;
    }
    i64 total = resolution + aspect_points + title_points + style_bonus + filter_bonus;
    return min<i64>(10000, total);
}

i64 engine::checksum_for(const Entity &entity) {
    string text = entity.ident + "|" + to_string(entity.width) + "|"
        + to_string(entity.height) + "|" + entity.title + "|"
        + entity.style + "|" + entity.filter_name;
    i64 value = 17;
    for (char ch : text) {
        value = (value * 131 + static_cast<unsigned char>(ch)) % HASH_MOD;
    }
    return (value * 131 + 23) % HASH_MOD;
}

void engine::apply_render(Entity &entity) {
    entity.score = static_cast<int>(score_for(entity.width, entity.height,
        entity.title, entity.style, entity.filter_name));
    entity.checksum = checksum_for(entity);
    entity.state = "READY";
    entity.renders += 1;
}

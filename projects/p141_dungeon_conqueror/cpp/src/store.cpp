#include "app.hpp"

using namespace std;

void reset_game(Game &game, int width, int height, int hp, int atk) {
    game.inited = true;
    game.width = width;
    game.height = height;
    game.hero_hp = hp;
    game.hero_max = hp;
    game.hero_atk = atk;
    game.pos_x = 0;
    game.pos_y = 0;
    game.gold = 0;
    game.turns = 0;
    game.kills = 0;
    game.entities.clear();
}

Entity *find_entity(Game &game, const string &id) {
    for (size_t i = 0; i < game.entities.size(); i += 1) {
        if (game.entities[i].id == id) {
            return &game.entities[i];
        }
    }
    return nullptr;
}

int count_alive(Game &game, char kind) {
    int total = 0;
    for (size_t i = 0; i < game.entities.size(); i += 1) {
        const Entity &entity = game.entities[i];
        if (!entity.alive) {
            continue;
        }
        if (kind != 0 && entity.kind != kind) {
            continue;
        }
        total += 1;
    }
    return total;
}

vector<Entity *> sorted_entities(Game &game, char kind, bool alive_only) {
    vector<Entity *> selected;
    for (size_t i = 0; i < game.entities.size(); i += 1) {
        Entity &entity = game.entities[i];
        if (alive_only && !entity.alive) {
            continue;
        }
        if (kind != 0 && entity.kind != kind) {
            continue;
        }
        selected.push_back(&entity);
    }
    sort(selected.begin(), selected.end(), [](Entity *left, Entity *right) {
        return left->id < right->id;
    });
    return selected;
}

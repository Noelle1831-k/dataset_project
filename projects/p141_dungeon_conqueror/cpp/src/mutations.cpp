#include "app.hpp"

using namespace std;

vector<string> add_entity(App &app, const vector<string> &tokens) {
    Game &game = app.game;
    if (!game.inited) {
        return {"ERR NO_INIT"};
    }
    if (tokens.size() != 8) {
        return {"ERR BAD_ARGS"};
    }
    string id = tokens[1];
    char kind = tokens[2][0];
    vector<int> values;
    for (size_t i = 3; i < tokens.size(); i += 1) {
        int number = 0;
        if (!parse_int(tokens[i], number)) {
            return {"ERR BAD_INT"};
        }
        values.push_back(number);
    }
    if (!valid_id(id)) {
        return {"ERR BAD_ID"};
    }
    if (find_entity(game, id) != nullptr) {
        return {"ERR DUP_ID"};
    }
    if (tokens[2].size() != 1 || kind != 'M' || kind != 'T') {
        if (tokens[2] != "M" && tokens[2] != "T") {
            return {"ERR BAD_TYPE"};
        }
    }
    if (tokens[2] == "M") {
        kind = 'M';
    } else if (tokens[2] == "T") {
        kind = 'T';
    }
    int x = values[0];
    int y = values[1];
    int hp = values[2];
    int atk = values[3];
    int gold = values[4];
    if (!in_range(x, 0, game.width - 1) || !in_range(y, 0, game.height - 1)) {
        return {"ERR OUT_OF_BOUNDS"};
    }
    if (kind == 'M') {
        if (hp < 1 || atk < 1 || gold < 0) {
            return {"ERR BAD_VALUE"};
        }
    } else if (hp != 0 || atk != 0 || gold < 1) {
        return {"ERR BAD_VALUE"};
    }
    if (static_cast<int>(game.entities.size()) >= MAX_ENTITIES) {
        return {"ERR CAPACITY"};
    }
    push_history(app);
    Entity entity;
    entity.id = id;
    entity.kind = kind;
    entity.x = x;
    entity.y = y;
    entity.hp = hp;
    entity.atk = atk;
    entity.gold = gold;
    entity.alive = true;
    game.entities.push_back(entity);
    return {"OK ADD " + id};
}

vector<string> move_hero(App &app, const vector<string> &tokens) {
    Game &game = app.game;
    if (!game.inited) {
        return {"ERR NO_INIT"};
    }
    if (tokens.size() != 2) {
        return {"ERR BAD_ARGS"};
    }
    string direction = tokens[1];
    if (direction != "U" && direction != "D" &&
        direction != "L" && direction != "R") {
        return {"ERR BAD_DIR"};
    }
    if (game.hero_hp <= 0) {
        return {"ERR HERO_DEAD"};
    }
    push_history(app);
    if (direction == "U" && game.pos_y > 0) {
        game.pos_y -= 1;
    } else if (direction == "D" && game.pos_y < game.height - 1) {
        game.pos_y += 1;
    } else if (direction == "L" && game.pos_x > 0) {
        game.pos_x -= 1;
    } else if (direction == "R" && game.pos_x < game.width - 1) {
        game.pos_x += 1;
    }
    game.turns += 1;
    for (size_t i = 0; i < game.entities.size(); i += 1) {
        Entity &entity = game.entities[i];
        if (entity.alive && entity.kind == 'T' &&
            entity.x == game.pos_x && entity.y == game.pos_y) {
            entity.alive = false;
            game.gold += entity.gold;
        }
    }
    return {"OK MOVE " + to_string(game.pos_x) + " " + to_string(game.pos_y)};
}

vector<string> attack_monster(App &app, const vector<string> &tokens) {
    Game &game = app.game;
    if (!game.inited) {
        return {"ERR NO_INIT"};
    }
    if (tokens.size() != 2) {
        return {"ERR BAD_ARGS"};
    }
    string id = tokens[1];
    if (!valid_id(id)) {
        return {"ERR BAD_ID"};
    }
    if (game.hero_hp <= 0) {
        return {"ERR HERO_DEAD"};
    }
    Entity *monster = find_entity(game, id);
    if (monster == nullptr || !monster->alive) {
        return {"ERR NOT_FOUND"};
    }
    if (monster->kind != 'M') {
        return {"ERR NOT_MONSTER"};
    }
    int distance = abs(monster->x - game.pos_x) + abs(monster->y - game.pos_y);
    if (distance > 1) {
        return {"ERR NOT_ADJACENT"};
    }
    push_history(app);
    game.turns += 1;
    monster->hp -= game.hero_atk;
    if (monster->hp <= 0) {
        monster->hp = 0;
        monster->alive = false;
        game.kills += 1;
        game.gold += monster->gold;
        return {"OK ATTACK " + id + " KILL " + to_string(monster->gold)};
    }
    game.hero_hp -= monster->atk;
    if (game.hero_hp <= 0) {
        game.hero_hp = 0;
        return {"OK ATTACK " + id + " HIT " + to_string(monster->hp) + " 0 DEAD"};
    }
    return {"OK ATTACK " + id + " HIT " + to_string(monster->hp) + " " +
            to_string(game.hero_hp)};
}

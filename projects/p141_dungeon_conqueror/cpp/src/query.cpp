#include "app.hpp"

using namespace std;

string format_entity(const Entity &entity) {
    return "ENTITY " + entity.id + " " + string(1, entity.kind) + " " +
           to_string(entity.x) + " " + to_string(entity.y) + " " +
           to_string(entity.hp) + " " + to_string(entity.atk) + " " +
           to_string(entity.gold);
}

vector<string> emit_entities(const vector<Entity *> &entities) {
    vector<string> lines;
    for (size_t i = 0; i < entities.size(); i += 1) {
        lines.push_back(format_entity(*entities[i]));
    }
    lines.push_back("END " + to_string(entities.size()));
    return lines;
}

vector<string> run_query(Game &game, const vector<string> &tokens) {
    if (!game.inited) {
        return {"ERR NO_INIT"};
    }
    if (tokens.size() < 2) {
        return {"ERR BAD_ARGS"};
    }
    string mode = tokens[1];
    if (mode == "ALL" || mode == "MONSTERS" || mode == "TREASURES") {
        if (tokens.size() != 2) {
            return {"ERR BAD_ARGS"};
        }
        char kind = 0;
        if (mode == "MONSTERS") {
            kind = 'M';
        } else if (mode == "TREASURES") {
            kind = 'T';
        }
        return emit_entities(sorted_entities(game, kind, true));
    }
    if (mode == "ID") {
        if (tokens.size() != 3) {
            return {"ERR BAD_ARGS"};
        }
        if (!valid_id(tokens[2])) {
            return {"ERR BAD_ID"};
        }
        Entity *entity = find_entity(game, tokens[2]);
        if (entity == nullptr || !entity->alive) {
            return {"END 0"};
        }
        return emit_entities(vector<Entity *>{entity});
    }
    if (mode == "RANGE") {
        if (tokens.size() != 6) {
            return {"ERR BAD_ARGS"};
        }
        vector<int> values;
        for (size_t i = 2; i < tokens.size(); i += 1) {
            int number = 0;
            if (!parse_int(tokens[i], number)) {
                return {"ERR BAD_INT"};
            }
            values.push_back(number);
        }
        int x1 = values[0];
        int y1 = values[1];
        int x2 = values[2];
        int y2 = values[3];
        if (!in_range(x1, 0, game.width - 1) || !in_range(x2, 0, game.width - 1)) {
            return {"ERR BAD_RANGE"};
        }
        if (!in_range(y1, 0, game.height - 1) || !in_range(y2, 0, game.height - 1)) {
            return {"ERR BAD_RANGE"};
        }
        if (x1 > x2 || y1 > y2) {
            return {"ERR BAD_RANGE"};
        }
        vector<Entity *> chosen;
        vector<Entity *> ordered = sorted_entities(game, 0, true);
        for (size_t i = 0; i < ordered.size(); i += 1) {
            Entity *entity = ordered[i];
            if (entity->x >= x1 && entity->x <= x2 &&
                entity->y >= y1 && entity->y <= y2) {
                chosen.push_back(entity);
            }
        }
        return emit_entities(chosen);
    }
    if (mode == "RANK") {
        if (tokens.size() != 3) {
            return {"ERR BAD_ARGS"};
        }
        int amount = 0;
        if (!parse_int(tokens[2], amount)) {
            return {"ERR BAD_INT"};
        }
        if (!in_range(amount, 1, 100)) {
            return {"ERR BAD_COUNT"};
        }
        return top_monsters(game, amount);
    }
    return {"ERR BAD_MODE"};
}

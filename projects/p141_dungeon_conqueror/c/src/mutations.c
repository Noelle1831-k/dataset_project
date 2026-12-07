#include "app.h"

void cmd_add(App *state, char *tokens[], int count) {
    Game *game = &state->game;
    if (!game->inited) {
        emit_err("NO_INIT");
        return;
    }
    if (count != 8) {
        emit_err("BAD_ARGS");
        return;
    }
    int values[5];
    for (int i = 0; i < 5; i += 1) {
        if (!parse_int(tokens[i + 3], &values[i])) {
            emit_err("BAD_INT");
            return;
        }
    }
    const char *id = tokens[1];
    const char *kind_text = tokens[2];
    if (!valid_id(id)) {
        emit_err("BAD_ID");
        return;
    }
    if (find_entity(game, id) != NULL) {
        emit_err("DUP_ID");
        return;
    }
    if (strcmp(kind_text, "M") != 0 && strcmp(kind_text, "T") != 0) {
        emit_err("BAD_TYPE");
        return;
    }
    int x = values[0];
    int y = values[1];
    int hp = values[2];
    int atk = values[3];
    int gold = values[4];
    if (!in_range(x, 0, game->width - 1) || !in_range(y, 0, game->height - 1)) {
        emit_err("OUT_OF_BOUNDS");
        return;
    }
    if (strcmp(kind_text, "M") == 0) {
        if (hp < 1 || atk < 1 || gold < 0) {
            emit_err("BAD_VALUE");
            return;
        }
    } else if (hp != 0 || atk != 0 || gold < 1) {
        emit_err("BAD_VALUE");
        return;
    }
    if (game->count >= MAX_ENTITIES) {
        emit_err("CAPACITY");
        return;
    }
    push_history(state);
    Entity *entity = &game->entities[game->count];
    snprintf(entity->id, sizeof(entity->id), "%s", id);
    entity->kind = kind_text[0];
    entity->x = x;
    entity->y = y;
    entity->hp = hp;
    entity->atk = atk;
    entity->gold = gold;
    entity->alive = 1;
    game->count += 1;
    printf("OK ADD %s\n", id);
}

void cmd_move(App *state, char *tokens[], int count) {
    Game *game = &state->game;
    if (!game->inited) {
        emit_err("NO_INIT");
        return;
    }
    if (count != 2) {
        emit_err("BAD_ARGS");
        return;
    }
    const char *direction = tokens[1];
    if (strcmp(direction, "U") != 0 && strcmp(direction, "D") != 0 &&
        strcmp(direction, "L") != 0 && strcmp(direction, "R") != 0) {
        emit_err("BAD_DIR");
        return;
    }
    if (game->hero_hp <= 0) {
        emit_err("HERO_DEAD");
        return;
    }
    push_history(state);
    if (strcmp(direction, "U") == 0 && game->pos_y > 0) {
        game->pos_y -= 1;
    } else if (strcmp(direction, "D") == 0 && game->pos_y < game->height - 1) {
        game->pos_y += 1;
    } else if (strcmp(direction, "L") == 0 && game->pos_x > 0) {
        game->pos_x -= 1;
    } else if (strcmp(direction, "R") == 0 && game->pos_x < game->width - 1) {
        game->pos_x += 1;
    }
    game->turns += 1;
    for (int i = 0; i < game->count; i += 1) {
        Entity *entity = &game->entities[i];
        if (entity->alive && entity->kind == 'T' &&
            entity->x == game->pos_x && entity->y == game->pos_y) {
            entity->alive = 0;
            game->gold += entity->gold;
        }
    }
    printf("OK MOVE %d %d\n", game->pos_x, game->pos_y);
}

void cmd_attack(App *state, char *tokens[], int count) {
    Game *game = &state->game;
    if (!game->inited) {
        emit_err("NO_INIT");
        return;
    }
    if (count != 2) {
        emit_err("BAD_ARGS");
        return;
    }
    const char *id = tokens[1];
    if (!valid_id(id)) {
        emit_err("BAD_ID");
        return;
    }
    if (game->hero_hp <= 0) {
        emit_err("HERO_DEAD");
        return;
    }
    Entity *monster = find_entity(game, id);
    if (monster == NULL || !monster->alive) {
        emit_err("NOT_FOUND");
        return;
    }
    if (monster->kind != 'M') {
        emit_err("NOT_MONSTER");
        return;
    }
    int distance = abs(monster->x - game->pos_x) + abs(monster->y - game->pos_y);
    if (distance > 1) {
        emit_err("NOT_ADJACENT");
        return;
    }
    push_history(state);
    game->turns += 1;
    monster->hp -= game->hero_atk;
    if (monster->hp <= 0) {
        monster->hp = 0;
        monster->alive = 0;
        game->kills += 1;
        game->gold += monster->gold;
        printf("OK ATTACK %s KILL %d\n", id, monster->gold);
        return;
    }
    game->hero_hp -= monster->atk;
    if (game->hero_hp <= 0) {
        game->hero_hp = 0;
        printf("OK ATTACK %s HIT %d 0 DEAD\n", id, monster->hp);
        return;
    }
    printf("OK ATTACK %s HIT %d %d\n", id, monster->hp, game->hero_hp);
}

#include "app.h"

static void print_entity(const Entity *entity) {
    printf("ENTITY %s %c %d %d %d %d %d\n", entity->id, entity->kind,
           entity->x, entity->y, entity->hp, entity->atk, entity->gold);
}

static void print_selected(Entity *selected[], int count) {
    for (int i = 0; i < count; i += 1) {
        print_entity(selected[i]);
    }
    printf("END %d\n", count);
}

void cmd_query(Game *game, char *tokens[], int count) {
    if (!game->inited) {
        emit_err("NO_INIT");
        return;
    }
    if (count < 2) {
        emit_err("BAD_ARGS");
        return;
    }
    const char *mode = tokens[1];
    Entity *selected[MAX_ENTITIES];
    if (strcmp(mode, "ALL") == 0 || strcmp(mode, "MONSTERS") == 0 ||
        strcmp(mode, "TREASURES") == 0) {
        if (count != 2) {
            emit_err("BAD_ARGS");
            return;
        }
        char kind = 0;
        if (strcmp(mode, "MONSTERS") == 0) {
            kind = 'M';
        } else if (strcmp(mode, "TREASURES") == 0) {
            kind = 'T';
        }
        int total = sorted_entities(game, kind, 1, selected);
        print_selected(selected, total);
        return;
    }
    if (strcmp(mode, "ID") == 0) {
        if (count != 3) {
            emit_err("BAD_ARGS");
            return;
        }
        if (!valid_id(tokens[2])) {
            emit_err("BAD_ID");
            return;
        }
        Entity *entity = find_entity(game, tokens[2]);
        if (entity == NULL || !entity->alive) {
            printf("END 0\n");
            return;
        }
        print_entity(entity);
        printf("END 1\n");
        return;
    }
    if (strcmp(mode, "RANGE") == 0) {
        if (count != 6) {
            emit_err("BAD_ARGS");
            return;
        }
        int values[4];
        for (int i = 0; i < 4; i += 1) {
            if (!parse_int(tokens[i + 2], &values[i])) {
                emit_err("BAD_INT");
                return;
            }
        }
        int x1 = values[0];
        int y1 = values[1];
        int x2 = values[2];
        int y2 = values[3];
        if (!in_range(x1, 0, game->width - 1) || !in_range(x2, 0, game->width - 1)) {
            emit_err("BAD_RANGE");
            return;
        }
        if (!in_range(y1, 0, game->height - 1) || !in_range(y2, 0, game->height - 1)) {
            emit_err("BAD_RANGE");
            return;
        }
        if (x1 > x2 || y1 > y2) {
            emit_err("BAD_RANGE");
            return;
        }
        int total = sorted_entities(game, 0, 1, selected);
        int chosen = 0;
        for (int i = 0; i < total; i += 1) {
            Entity *entity = selected[i];
            if (entity->x >= x1 && entity->x <= x2 &&
                entity->y >= y1 && entity->y <= y2) {
                selected[chosen] = entity;
                chosen += 1;
            }
        }
        print_selected(selected, chosen);
        return;
    }
    if (strcmp(mode, "RANK") == 0) {
        if (count != 3) {
            emit_err("BAD_ARGS");
            return;
        }
        int amount = 0;
        if (!parse_int(tokens[2], &amount)) {
            emit_err("BAD_INT");
            return;
        }
        if (!in_range(amount, 1, 100)) {
            emit_err("BAD_COUNT");
            return;
        }
        top_monsters(game, amount);
        return;
    }
    emit_err("BAD_MODE");
}

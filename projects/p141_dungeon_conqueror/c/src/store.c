#include "app.h"

static int compare_id(const void *left, const void *right) {
    Entity *first = *(Entity * const *)left;
    Entity *second = *(Entity * const *)right;
    return strcmp(first->id, second->id);
}

void reset_game(Game *game, int width, int height, int hp, int atk) {
    game->inited = 1;
    game->width = width;
    game->height = height;
    game->hero_hp = hp;
    game->hero_max = hp;
    game->hero_atk = atk;
    game->pos_x = 0;
    game->pos_y = 0;
    game->gold = 0;
    game->turns = 0;
    game->kills = 0;
    game->count = 0;
}

Entity *find_entity(Game *game, const char *id) {
    for (int i = 0; i < game->count; i += 1) {
        if (strcmp(game->entities[i].id, id) == 0) {
            return &game->entities[i];
        }
    }
    return NULL;
}

int count_alive(Game *game, char kind) {
    int total = 0;
    for (int i = 0; i < game->count; i += 1) {
        Entity *entity = &game->entities[i];
        if (!entity->alive) {
            continue;
        }
        if (kind != 0 && entity->kind != kind) {
            continue;
        }
        total += 1;
    }
    return total;
}

int sorted_entities(Game *game, char kind, int alive_only, Entity **out) {
    int selected = 0;
    for (int i = 0; i < game->count; i += 1) {
        Entity *entity = &game->entities[i];
        if (alive_only && !entity->alive) {
            continue;
        }
        if (kind != 0 && entity->kind != kind) {
            continue;
        }
        out[selected] = entity;
        selected += 1;
    }
    qsort(out, (size_t)selected, sizeof(Entity *), compare_id);
    return selected;
}

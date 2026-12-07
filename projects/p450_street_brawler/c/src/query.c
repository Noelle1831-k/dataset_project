#include "app.h"

static void entity_line(const Entity *entity, char *out) {
    int alive = entity->alive ? 1 : 0;
    snprintf(out, LINE_MAX_LEN, "E %s %s %d %d %d %d %d", entity->ident, entity->name,
             entity->hp, entity->atk, entity->tier, entity->guard, alive);
}

static bool matches(const Entity *entity, const char *mode, const char *text_arg, int int_arg) {
    if (strcmp(mode, "all") == 0) {
        return true;
    }
    if (strcmp(mode, "alive") == 0) {
        return entity->alive;
    }
    if (strcmp(mode, "tier") == 0) {
        return entity->tier == int_arg;
    }
    if (strcmp(mode, "hp") == 0) {
        return entity->hp >= int_arg;
    }
    if (strcmp(mode, "name") == 0) {
        size_t length = strlen(text_arg);
        if (strlen(entity->name) < length) {
            return false;
        }
        return strncmp(entity->name, text_arg, length) == 0;
    }
    return false;
}

static int compare_ident(const void *left, const void *right) {
    const Entity *a = *(Entity *const *)left;
    const Entity *b = *(Entity *const *)right;
    return strcmp(a->ident, b->ident);
}

int run_query(World *world, const char *mode, const char *text_arg, int int_arg,
              char lines[][LINE_MAX_LEN], int capacity) {
    Entity *chosen[MAX_ENTITIES];
    int count = 0;
    for (int i = 0; i < world->entity_count; i += 1) {
        Entity *entity = &world->entities[i];
        if (!entity->used) {
            continue;
        }
        if (matches(entity, mode, text_arg, int_arg)) {
            chosen[count] = entity;
            count += 1;
        }
    }
    qsort(chosen, (size_t)count, sizeof(Entity *), compare_ident);
    if (capacity < 1) {
        return 0;
    }
    snprintf(lines[0], LINE_MAX_LEN, "Q %d", count);
    int used = 1;
    for (int i = 0; i < count && used < capacity; i += 1) {
        entity_line(chosen[i], lines[used]);
        used += 1;
    }
    return used;
}

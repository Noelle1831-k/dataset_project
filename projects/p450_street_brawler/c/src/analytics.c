#include "app.h"

int total_hp(World *world) {
    Entity *alive[MAX_ENTITIES];
    int count = alive_entities(world, alive, MAX_ENTITIES);
    int total = 0;
    for (int i = 0; i < count; i += 1) {
        total += alive[i]->hp;
    }
    return total;
}

int average_hp(World *world) {
    Entity *alive[MAX_ENTITIES];
    int count = alive_entities(world, alive, MAX_ENTITIES);
    if (count == 0) {
        return 0;
    }
    return total_hp(world) / count;
}

int build_stats(World *world, char lines[][LINE_MAX_LEN], int capacity) {
    Entity *alive[MAX_ENTITIES];
    int count = alive_entities(world, alive, MAX_ENTITIES);
    Entity *leader = top_entity(world);
    char leader_id[24];
    if (leader != NULL) {
        snprintf(leader_id, sizeof(leader_id), "%s", leader->ident);
    } else {
        snprintf(leader_id, sizeof(leader_id), "none");
    }
    if (capacity < 1) {
        return 0;
    }
    snprintf(lines[0], LINE_MAX_LEN, "STATS %d %d %d %d %s %d %d %d %d", count,
             world->defeated, total_hp(world), average_hp(world), leader_id,
             world->damage, world->hits, world->energy, world->score);
    return 1;
}

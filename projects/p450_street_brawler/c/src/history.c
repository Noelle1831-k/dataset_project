#include "app.h"

void record(World *world, int kind, int slot) {
    if (world->journal_count >= JOURNAL_LIMIT) {
        memmove(&world->journal[0], &world->journal[1],
                (size_t)(JOURNAL_LIMIT - 1) * sizeof(JournalEntry));
        world->journal_count = JOURNAL_LIMIT - 1;
    }
    JournalEntry *entry = &world->journal[world->journal_count];
    entry->kind = kind;
    entry->slot = slot;
    entry->hp = 0;
    entry->guard = 0;
    entry->alive = false;
    entry->used = false;
    if (slot >= 0 && slot < world->entity_count) {
        Entity *entity = &world->entities[slot];
        entry->hp = entity->hp;
        entry->guard = entity->guard;
        entry->alive = entity->alive;
        entry->used = entity->used;
    }
    entry->score = world->score;
    entry->energy = world->energy;
    entry->damage = world->damage;
    entry->hits = world->hits;
    entry->defeated = world->defeated;
    world->journal_count += 1;
}

void restore(World *world, const JournalEntry *entry) {
    int slot = entry->slot;
    if (slot >= 0 && slot < world->entity_count) {
        Entity *entity = &world->entities[slot];
        entity->used = entry->used;
        entity->alive = entry->alive;
        entity->hp = entry->hp;
        entity->guard = entry->guard;
    }
    world->score = entry->score;
    world->energy = entry->energy;
    world->damage = entry->damage;
    world->hits = entry->hits;
    world->defeated = entry->defeated;
}

int undo(World *world, int count) {
    int applied = 0;
    while (applied < count && world->journal_count > 0) {
        JournalEntry entry = world->journal[world->journal_count - 1];
        world->journal_count -= 1;
        restore(world, &entry);
        applied += 1;
    }
    return applied;
}

int depth(const World *world) {
    return world->journal_count;
}

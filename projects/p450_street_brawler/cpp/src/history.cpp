#include "app.hpp"

void record(World &world, int kind, int slot) {
    if (static_cast<int>(world.journal.size()) >= JOURNAL_LIMIT) {
        world.journal.erase(world.journal.begin());
    }
    JournalEntry entry;
    entry.kind = kind;
    entry.slot = slot;
    entry.hp = 0;
    entry.guard = 0;
    entry.alive = false;
    entry.used = false;
    if (slot >= 0 && slot < static_cast<int>(world.entities.size())) {
        Entity &entity = world.entities[static_cast<size_t>(slot)];
        entry.hp = entity.hp;
        entry.guard = entity.guard;
        entry.alive = entity.alive;
        entry.used = entity.used;
    }
    entry.score = world.score;
    entry.energy = world.energy;
    entry.damage = world.damage;
    entry.hits = world.hits;
    entry.defeated = world.defeated;
    world.journal.push_back(entry);
}

void restore(World &world, const JournalEntry &entry) {
    int slot = entry.slot;
    if (slot >= 0 && slot < static_cast<int>(world.entities.size())) {
        Entity &entity = world.entities[static_cast<size_t>(slot)];
        entity.used = entry.used;
        entity.alive = entry.alive;
        entity.hp = entry.hp;
        entity.guard = entry.guard;
    }
    world.score = entry.score;
    world.energy = entry.energy;
    world.damage = entry.damage;
    world.hits = entry.hits;
    world.defeated = entry.defeated;
}

int undo(World &world, int count) {
    int applied = 0;
    while (applied < count && !world.journal.empty()) {
        JournalEntry entry = world.journal.back();
        world.journal.pop_back();
        restore(world, entry);
        applied += 1;
    }
    return applied;
}

int depth(const World &world) {
    return static_cast<int>(world.journal.size());
}

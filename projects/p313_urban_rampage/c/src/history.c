#include "app.h"

void history_clear(History *hist) {
    hist->depth = 0;
}

int history_depth(const History *hist) {
    return hist->depth;
}

static void history_push(History *hist, int create, const District *snap) {
    if (hist->depth >= UNDO_MAX) {
        int i = 0;
        while (i + 1 < UNDO_MAX) {
            hist->entries[i] = hist->entries[i + 1];
            i += 1;
        }
        hist->depth = UNDO_MAX - 1;
    }
    hist->entries[hist->depth].create = create;
    hist->entries[hist->depth].snap = *snap;
    hist->depth += 1;
}

void history_record_create(History *hist, const District *snap) {
    history_push(hist, 1, snap);
}

void history_record_update(History *hist, const District *snap) {
    history_push(hist, 0, snap);
}

int history_undo(History *hist, int count, World *world) {
    int applied = 0;
    while (applied < count && hist->depth > 0) {
        hist->depth -= 1;
        Entry entry = hist->entries[hist->depth];
        if (entry.create) {
            world_remove(world, entry.snap.id);
        } else {
            District *node = world_find(world, entry.snap.id);
            if (node != NULL) {
                *node = entry.snap;
            }
        }
        applied += 1;
        world->tick -= 1;
    }
    return applied;
}

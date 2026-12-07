#include "app.h"

Snapshot history_capture(const World *world) {
    Snapshot snap;
    snap.gold = world->gold;
    snap.supply = world->supply;
    snap.turn = world->turn;
    snap.reserve = world->reserve;
    for (int i = 0; i < SECTOR_COUNT; ++i) {
        snap.sectors[i] = world->sectors[i];
    }
    return snap;
}

void history_apply(World *world, const Snapshot *snap) {
    world->gold = snap->gold;
    world->supply = snap->supply;
    world->turn = snap->turn;
    world->reserve = snap->reserve;
    for (int i = 0; i < SECTOR_COUNT; ++i) {
        world->sectors[i] = snap->sectors[i];
    }
}

int history_record(World *world) {
    if (!world->initialized) {
        return 0;
    }
    if (world->hist_count >= MAX_HISTORY) {
        for (int i = 1; i < MAX_HISTORY; ++i) {
            world->history[i - 1] = world->history[i];
        }
        world->hist_count = MAX_HISTORY - 1;
    }
    world->history[world->hist_count] = history_capture(world);
    world->hist_count += 1;
    return world->hist_count;
}

bool history_undo(World *world, int *depth, int *turn) {
    if (world->hist_count == 0) {
        return false;
    }
    world->hist_count -= 1;
    Snapshot snap = world->history[world->hist_count];
    history_apply(world, &snap);
    *depth = world->hist_count;
    *turn = world->turn;
    return true;
}

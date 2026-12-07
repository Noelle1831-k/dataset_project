#include "app.h"

static void snapshot_from_world(Snapshot *snap, const World *world) {
    snap->count = world->count;
    snap->points = world->points;
    snap->unlocked_count = world->unlocked_count;
    for (int i = 0; i < world->count; i += 1) {
        fighter_copy(&snap->fighters[i], &world->fighters[i]);
    }
    for (int i = 0; i < world->unlocked_count; i += 1) {
        snprintf(snap->unlocked[i], MAX_TOKEN, "%s", world->unlocked[i]);
    }
}

int history_push(World *world) {
    if (world->snap_count >= MAX_SNAPSHOTS) {
        memmove(&world->snapshots[0], &world->snapshots[1],
                sizeof(Snapshot) * (size_t)(MAX_SNAPSHOTS - 1));
        world->snap_count = MAX_SNAPSHOTS - 1;
    }
    Snapshot *snap = &world->snapshots[world->snap_count];
    snapshot_from_world(snap, world);
    world->snap_count += 1;
    return 1;
}

static void restore_world(World *world, const Snapshot *snap) {
    world->count = snap->count;
    world->points = snap->points;
    world->unlocked_count = snap->unlocked_count;
    for (int i = 0; i < snap->count; i += 1) {
        fighter_copy(&world->fighters[i], &snap->fighters[i]);
    }
    for (int i = 0; i < snap->unlocked_count; i += 1) {
        snprintf(world->unlocked[i], MAX_TOKEN, "%s", snap->unlocked[i]);
    }
}

long long history_undo(World *world, long long steps) {
    long long applied = 0;
    while (applied < steps && world->snap_count > 0) {
        Snapshot snap = world->snapshots[world->snap_count - 1];
        world->snap_count -= 1;
        restore_world(world, &snap);
        applied += 1;
    }
    return applied;
}

#include "app.h"

Snapshot *snapshot_world(const World *world) {
    Snapshot *snap = (Snapshot *)malloc(sizeof(Snapshot));
    if (snap == NULL) {
        return NULL;
    }
    snap->active = world->has_race;
    snap->length = world->length;
    snap->tick = world->tick;
    snap->car_count = world->car_count;
    snap->cars = NULL;
    if (world->car_count > 0) {
        size_t bytes = (size_t)world->car_count * sizeof(Car);
        snap->cars = (Car *)malloc(bytes);
        if (snap->cars == NULL) {
            free(snap);
            return NULL;
        }
        memcpy(snap->cars, world->cars, bytes);
    }
    return snap;
}

void free_snapshot(Snapshot *snap) {
    if (snap == NULL) {
        return;
    }
    free(snap->cars);
    free(snap);
}

void restore_world(World *world, const Snapshot *snap) {
    world->has_race = snap->active;
    world->length = snap->length;
    world->tick = snap->tick;
    world->car_count = snap->car_count;
    if (snap->car_count > 0 && snap->cars != NULL) {
        size_t bytes = (size_t)snap->car_count * sizeof(Car);
        memcpy(world->cars, snap->cars, bytes);
    }
}

void push_undo(World *world, const char *label) {
    if (world->undo_count >= MAX_UNDO) {
        free_snapshot(world->undo[0].state);
        memmove(world->undo, world->undo + 1,
                (size_t)(MAX_UNDO - 1) * sizeof(UndoEntry));
        world->undo_count = MAX_UNDO - 1;
    }
    Snapshot *snap = snapshot_world(world);
    if (snap == NULL) {
        return;
    }
    UndoEntry *entry = &world->undo[world->undo_count];
    snprintf(entry->label, sizeof(entry->label), "%s", label);
    entry->state = snap;
    world->undo_count += 1;
}

void clear_undo(World *world) {
    for (int i = 0; i < world->undo_count; i += 1) {
        free_snapshot(world->undo[i].state);
        world->undo[i].state = NULL;
    }
    world->undo_count = 0;
}

int undo_cmd(World *world, char *out, size_t out_size) {
    if (world->undo_count == 0) {
        return DASH_NO_UNDO;
    }
    UndoEntry entry = world->undo[world->undo_count - 1];
    world->undo_count -= 1;
    restore_world(world, entry.state);
    snprintf(out, out_size, "OK UNDO %s", entry.label);
    free_snapshot(entry.state);
    return DASH_OK;
}

#include "app.h"

void store_init(Store *store) {
    memset(store, 0, sizeof(Store));
    store->room = 1;
    store->ready = 0;
    store->count = 0;
}

void store_reset(Store *store, int rooms, int gold) {
    int i = 0;
    store->rooms = rooms;
    store->gold = gold;
    store->score = 0;
    store->moves = 0;
    store->room = 1;
    store->seq = 0;
    store->ready = 1;
    store->count = 0;
    while (i <= MAX_PUZZLES) {
        store->index[i] = -1;
        i += 1;
    }
}

int store_add(Store *store, int room, const char *kind, int difficulty, int reward) {
    Puzzle *puzzle;
    if (store->count >= MAX_PUZZLES) {
        return -1;
    }
    store->seq += 1;
    puzzle = &store->items[store->count];
    puzzle->pid = store->seq;
    puzzle->room = room;
    strncpy(puzzle->kind, kind, sizeof(puzzle->kind) - 1);
    puzzle->kind[sizeof(puzzle->kind) - 1] = '\0';
    puzzle->difficulty = difficulty;
    puzzle->reward = reward;
    puzzle->hints = 0;
    puzzle->solved = 0;
    store->index[puzzle->pid] = store->count;
    store->count += 1;
    return puzzle->pid;
}

Puzzle *store_find(Store *store, int pid) {
    int position;
    if (pid < 1 || pid > store->seq) {
        return NULL;
    }
    position = store->index[pid];
    if (position < 0 || position >= store->count) {
        return NULL;
    }
    return &store->items[position];
}

Snapshot *store_snapshot(Store *store) {
    Snapshot *snap = (Snapshot *)malloc(sizeof(Snapshot));
    int i;
    if (snap == NULL) {
        return NULL;
    }
    snap->rooms = store->rooms;
    snap->gold = store->gold;
    snap->score = store->score;
    snap->moves = store->moves;
    snap->room = store->room;
    snap->seq = store->seq;
    snap->ready = store->ready;
    snap->count = store->count;
    snap->rows = NULL;
    if (store->count > 0) {
        snap->rows = (Puzzle *)malloc(sizeof(Puzzle) * (size_t)store->count);
        if (snap->rows == NULL) {
            free(snap);
            return NULL;
        }
        for (i = 0; i < store->count; i += 1) {
            snap->rows[i] = store->items[i];
        }
    }
    return snap;
}

void snapshot_free(Snapshot *snap) {
    if (snap == NULL) {
        return;
    }
    free(snap->rows);
    free(snap);
}

void store_restore(Store *store, const Snapshot *snap) {
    int i;
    store->rooms = snap->rooms;
    store->gold = snap->gold;
    store->score = snap->score;
    store->moves = snap->moves;
    store->room = snap->room;
    store->seq = snap->seq;
    store->ready = snap->ready;
    store->count = snap->count;
    for (i = 0; i < store->count; i += 1) {
        store->items[i] = snap->rows[i];
        store->index[store->items[i].pid] = i;
    }
}

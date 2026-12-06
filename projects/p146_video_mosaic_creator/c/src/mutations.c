#include "app.h"

int create_project(Store *store, const char *pid, int rows, int cols, Err *err) {
    if (find_project(store, pid) != NULL) {
        return fail(err, "EXISTS");
    }
    if (store->project_count >= MAX_PROJECTS) {
        return fail(err, "FULL");
    }
    if (!history_record(store, ACT_CREATE, pid, "", NULL, -1, err)) {
        return 0;
    }
    add_project(store, pid, rows, cols);
    printf("OK CREATE %s %d %d\n", pid, rows, cols);
    return 1;
}

int add_clip_command(Store *store, const char *pid, const char *cid,
                     int cell, long long duration_ms, long long speed_bp, Err *err) {
    Project *project = find_project(store, pid);
    if (project == NULL) {
        return fail(err, "NOT_FOUND");
    }
    if (find_clip(store, cid) != NULL) {
        return fail(err, "EXISTS");
    }
    if (store->clip_count >= MAX_CLIPS) {
        return fail(err, "FULL");
    }
    if (cell >= cell_count(project)) {
        return fail(err, "RANGE");
    }
    if (cell_owner(store, pid, cell) != NULL) {
        return fail(err, "OCCUPIED");
    }
    if (!history_record(store, ACT_ADD, pid, cid, NULL, -1, err)) {
        return 0;
    }
    int index = add_clip(store, pid, cid, cell, duration_ms, speed_bp);
    if (index < 0) {
        return fail(err, "FULL");
    }
    printf("OK ADD %s %d\n", cid, cell);
    return 1;
}

int move_clip_command(Store *store, const char *cid, int cell, Err *err) {
    Clip *clip = find_clip(store, cid);
    if (clip == NULL) {
        return fail(err, "NOT_FOUND");
    }
    Project *project = find_project(store, clip->project_id);
    if (project == NULL) {
        return fail(err, "NOT_FOUND");
    }
    if (cell >= cell_count(project)) {
        return fail(err, "RANGE");
    }
    Clip *owner = cell_owner(store, clip->project_id, cell);
    if (owner != NULL && strcmp(owner->id, cid) != 0) {
        return fail(err, "OCCUPIED");
    }
    int clip_index = find_clip_index(store, cid);
    if (!history_record(store, ACT_MOVE, clip->project_id, cid, clip, clip_index, err)) {
        return 0;
    }
    clip->cell = cell;
    printf("OK MOVE %s %d\n", cid, cell);
    return 1;
}

int update_clip_command(Store *store, const char *cid,
                        long long duration_ms, long long speed_bp, Err *err) {
    Clip *clip = find_clip(store, cid);
    if (clip == NULL) {
        return fail(err, "NOT_FOUND");
    }
    int clip_index = find_clip_index(store, cid);
    if (!history_record(store, ACT_UPDATE, clip->project_id, cid, clip, clip_index, err)) {
        return 0;
    }
    clip->duration_ms = duration_ms;
    clip->speed_bp = speed_bp;
    printf("OK UPDATE %s %lld %lld\n", cid, duration_ms, speed_bp);
    return 1;
}

int remove_clip_command(Store *store, const char *cid, Err *err) {
    Clip *clip = find_clip(store, cid);
    if (clip == NULL) {
        return fail(err, "NOT_FOUND");
    }
    int clip_index = find_clip_index(store, cid);
    if (!history_record(store, ACT_REMOVE, clip->project_id, cid, clip, clip_index, err)) {
        return 0;
    }
    clip->active = 0;
    printf("OK REMOVE %s\n", cid);
    return 1;
}

#include "app.h"

void copy_id(char *target, const char *source) {
    strncpy(target, source, MAX_ID - 1);
    target[MAX_ID - 1] = '\0';
}

Project *find_project(Store *store, const char *pid) {
    int index = 0;
    while (index < store->project_count) {
        Project *project = &store->projects[index];
        if (project->active && strcmp(project->id, pid) == 0) {
            return project;
        }
        index += 1;
    }
    return NULL;
}

int find_project_index(Store *store, const char *pid) {
    int index = 0;
    while (index < store->project_count) {
        if (store->projects[index].active &&
            strcmp(store->projects[index].id, pid) == 0) {
            return index;
        }
        index += 1;
    }
    return -1;
}

Clip *find_clip(Store *store, const char *cid) {
    int index = find_clip_index(store, cid);
    if (index < 0) {
        return NULL;
    }
    return &store->clips[index];
}

int find_clip_index(Store *store, const char *cid) {
    int index = 0;
    while (index < store->clip_count) {
        if (store->clips[index].active &&
            strcmp(store->clips[index].id, cid) == 0) {
            return index;
        }
        index += 1;
    }
    return -1;
}

Clip *cell_owner(Store *store, const char *pid, int cell) {
    int index = 0;
    while (index < store->clip_count) {
        Clip *clip = &store->clips[index];
        if (clip->active && strcmp(clip->project_id, pid) == 0 &&
            clip->cell == cell) {
            return clip;
        }
        index += 1;
    }
    return NULL;
}

int cell_count(const Project *project) {
    return project->rows * project->cols;
}

int add_project(Store *store, const char *pid, int rows, int cols) {
    if (store->project_count >= MAX_PROJECTS) {
        return -1;
    }
    Project *project = &store->projects[store->project_count];
    copy_id(project->id, pid);
    project->rows = rows;
    project->cols = cols;
    project->active = 1;
    store->project_count += 1;
    return store->project_count - 1;
}

int add_clip(Store *store, const char *pid, const char *cid,
             int cell, long long duration_ms, long long speed_bp) {
    if (store->clip_count >= MAX_CLIPS) {
        return -1;
    }
    Clip *clip = &store->clips[store->clip_count];
    copy_id(clip->id, cid);
    copy_id(clip->project_id, pid);
    clip->cell = cell;
    clip->duration_ms = duration_ms;
    clip->speed_bp = speed_bp;
    clip->active = 1;
    store->clip_count += 1;
    return store->clip_count - 1;
}

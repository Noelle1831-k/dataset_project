#include "common.h"

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
}

int reg_frame_count(const Registry *registry) {
    return registry->frame_count;
}

int reg_project_count(const Registry *registry) {
    return registry->project_count;
}

Frame *reg_find_frame(Registry *registry, const char *id) {
    for (int i = 0; i < registry->frame_count; ++i) {
        if (strcmp(registry->frames[i].id, id) == 0) {
            return &registry->frames[i];
        }
    }
    return NULL;
}

Project *reg_find_project(Registry *registry, const char *id) {
    for (int i = 0; i < registry->project_count; ++i) {
        if (strcmp(registry->projects[i].id, id) == 0) {
            return &registry->projects[i];
        }
    }
    return NULL;
}

StatusCode reg_add_frame(Registry *registry, const Frame *frame) {
    if (reg_find_frame(registry, frame->id) != NULL) {
        return ST_EXISTS;
    }
    if (registry->frame_count >= P387_MAX_FRAMES) {
        return ST_LIMIT;
    }
    registry->frames[registry->frame_count++] = *frame;
    return ST_OK;
}

StatusCode reg_remove_frame(Registry *registry, const char *id) {
    for (int i = 0; i < registry->frame_count; ++i) {
        if (strcmp(registry->frames[i].id, id) != 0) {
            continue;
        }
        for (int j = i + 1; j < registry->frame_count; ++j) {
            registry->frames[j - 1] = registry->frames[j];
        }
        registry->frame_count--;
        return ST_OK;
    }
    return ST_NOT_FOUND;
}

StatusCode reg_add_project(Registry *registry, const Project *project) {
    if (reg_find_project(registry, project->id) != NULL) {
        return ST_EXISTS;
    }
    if (registry->project_count >= P387_MAX_PROJECTS) {
        return ST_LIMIT;
    }
    registry->projects[registry->project_count++] = *project;
    return ST_OK;
}

void reg_restore(Registry *registry, const Snapshot *snapshot) {
    registry->frame_count = snapshot->frame_count;
    for (int i = 0; i < snapshot->frame_count; ++i) {
        registry->frames[i] = snapshot->frames[i];
    }
    registry->project_count = snapshot->project_count;
    for (int i = 0; i < snapshot->project_count; ++i) {
        registry->projects[i] = snapshot->projects[i];
    }
}

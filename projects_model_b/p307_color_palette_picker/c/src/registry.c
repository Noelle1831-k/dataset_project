#include "common.h"

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(*reg));
}

Project *reg_find_project(Registry *reg, const char *project_id) {
    for (int i = 0; i < reg->count; i++) {
        if (strcmp(reg->projects[i].id, project_id) == 0) {
            return &reg->projects[i];
        }
    }
    return NULL;
}

const Project *reg_find_project_const(const Registry *reg,
                                      const char *project_id) {
    for (int i = 0; i < reg->count; i++) {
        if (strcmp(reg->projects[i].id, project_id) == 0) {
            return &reg->projects[i];
        }
    }
    return NULL;
}

bool reg_create(Registry *reg, const char *project_id) {
    if (reg_find_project(reg, project_id) != NULL || reg->count >= MAX_PROJECTS) {
        return false;
    }
    Project *project = &reg->projects[reg->count];
    memset(project, 0, sizeof(*project));
    memcpy(project->id, project_id, strlen(project_id) + 1);
    reg->count++;
    return true;
}

Color *reg_find_color(Project *project, const char *hex) {
    if (project == NULL) {
        return NULL;
    }
    for (int i = 0; i < project->colors.count; i++) {
        if (strcmp(project->colors.items[i].hex, hex) == 0) {
            return &project->colors.items[i];
        }
    }
    return NULL;
}

bool reg_add(Registry *reg, const char *project_id, const Color *color) {
    Project *project = reg_find_project(reg, project_id);
    if (project == NULL || project->colors.count >= MAX_COLORS) {
        return false;
    }
    project->colors.items[project->colors.count] = *color;
    project->colors.count++;
    reg->add_calls++;
    return true;
}

bool reg_update(Registry *reg, const char *project_id, const char *hex,
                int64_t weight) {
    Project *project = reg_find_project(reg, project_id);
    Color *color = reg_find_color(project, hex);
    if (color == NULL) {
        return false;
    }
    color->weight = weight;
    return true;
}

bool reg_remove(Registry *reg, const char *project_id, const char *hex) {
    Project *project = reg_find_project(reg, project_id);
    if (project == NULL) {
        return false;
    }
    for (int i = 0; i < project->colors.count; i++) {
        if (strcmp(project->colors.items[i].hex, hex) == 0) {
            for (int j = i; j + 1 < project->colors.count; j++) {
                project->colors.items[j] = project->colors.items[j + 1];
            }
            project->colors.count--;
            reg->remove_calls++;
            return true;
        }
    }
    return false;
}

void reg_snapshot(const Project *project, Snapshot *out) {
    out->count = 0;
    if (project == NULL) {
        return;
    }
    out->count = project->colors.count;
    for (int i = 0; i < out->count; i++) {
        memcpy(out->pairs[i].hex, project->colors.items[i].hex, 7);
        out->pairs[i].weight = project->colors.items[i].weight;
    }
}

int reg_restore(Registry *reg, const char *project_id,
                const Snapshot *snapshot) {
    Project *project = reg_find_project(reg, project_id);
    if (project == NULL) {
        return 0;
    }
    project->colors.count = 0;
    for (int i = 0; i < snapshot->count; i++) {
        Color color;
        dom_build_color(snapshot->pairs[i].hex, snapshot->pairs[i].weight,
                        &color);
        project->colors.items[project->colors.count] = color;
        project->colors.count++;
    }
    return project->colors.count;
}

int reg_project_count(const Registry *reg) {
    return reg->count;
}

bool reg_at_capacity(const Registry *reg) {
    return reg->count >= MAX_PROJECTS;
}

size_t reg_total_swatches(const Registry *reg) {
    size_t total = 0;
    for (int i = 0; i < reg->count; i++) {
        total += (size_t)reg->projects[i].colors.count;
    }
    return total;
}

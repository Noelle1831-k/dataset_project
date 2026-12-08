#include "common.h"

void reg_init(Registry *reg) { memset(reg, 0, sizeof(*reg)); }

Clip *reg_find_clip(Registry *reg, const char *id) {
    int i;
    for (i = 0; i < reg->clip_count; i++)
        if (strcmp(reg->clips[i].id, id) == 0) return &reg->clips[i];
    return NULL;
}

Project *reg_find_project(Registry *reg, const char *id) {
    int i;
    for (i = 0; i < reg->project_count; i++)
        if (strcmp(reg->projects[i].id, id) == 0) return &reg->projects[i];
    return NULL;
}

StatusCode reg_add_clip(Registry *reg, const Clip *clip) {
    if (reg->clip_count >= MAX_CLIPS) return ST_EMPTY;
    reg->clips[reg->clip_count++] = *clip;
    return ST_OK;
}

StatusCode reg_add_project(Registry *reg, const Project *project) {
    Project *existing = reg_find_project(reg, project->id);
    if (existing != NULL) { *existing = *project; return ST_OK; }
    if (reg->project_count >= MAX_PROJECTS) return ST_EMPTY;
    reg->projects[reg->project_count++] = *project;
    return ST_OK;
}

int reg_projects_using(const Registry *reg, const char *cid, char ids[][LEX_ID_CAP]) {
    int i, j, used = 0;
    for (i = 0; i < reg->project_count; i++) {
        for (j = 0; j < reg->projects[i].clip_count; j++) {
            if (strcmp(reg->projects[i].clip_ids[j], cid) == 0) {
                snprintf(ids[used], LEX_ID_CAP, "%s", reg->projects[i].id);
                used++;
                break;
            }
        }
    }
    return used;
}

void reg_remove_clip(Registry *reg, const char *cid) {
    int i;
    for (i = 0; i < reg->clip_count; i++) {
        if (strcmp(reg->clips[i].id, cid) == 0) {
            if (i + 1 < reg->clip_count)
                memmove(&reg->clips[i], &reg->clips[i + 1],
                        sizeof(Clip) * (size_t)(reg->clip_count - i - 1));
            reg->clip_count--;
            return;
        }
    }
}

int reg_rebuild(Registry *reg, char ids[][LEX_ID_CAP], int count) {
    int i, rebuilt = 0;
    for (i = 0; i < count; i++) {
        Project *project = reg_find_project(reg, ids[i]);
        if (project != NULL) {
            Project next;
            if (dom_assemble(project->id, project->clip_ids, project->clip_count,
                             project->mode, project->requested, reg, &next) == ST_OK) {
                *project = next;
                rebuilt++;
            }
        }
    }
    return rebuilt;
}

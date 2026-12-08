#include "common.h"

static const char *FIELDS[6] = {"duration", "fps", "width", "height", "bitrate", "quality"};
static const char *ID_FIELDS[7] = {"id", "duration", "fps", "width", "height", "bitrate", "quality"};
static const char *STITCH_FIELDS[4] = {"project", "clips", "mode", "overlap"};

void ops_register(Registry *reg, Journal *jrn, const Args *args, char out[], size_t cap) {
    int i;
    int64_t values[6];
    Clip clip;
    if (!lex_only(args, ID_FIELDS, 7) || !lex_has(args, "id")) {
        snprintf(out, cap, "ERR SYNTAX"); return;
    }
    for (i = 0; i < 6; i++) if (!lex_has(args, FIELDS[i])) {
        snprintf(out, cap, "ERR SYNTAX"); return;
    }
    if (!lex_is_id(lex_get(args, "id", ""))) { snprintf(out, cap, "ERR ARG"); return; }
    for (i = 0; i < 6; i++) {
        if (!lex_bounded(lex_get(args, FIELDS[i], ""), -1000000000000LL,
                         1000000000000LL, &values[i]) || !dom_valid_field(FIELDS[i], values[i])) {
            snprintf(out, cap, "ERR ARG"); return;
        }
    }
    if (reg_find_clip(reg, lex_get(args, "id", "")) != NULL) {
        snprintf(out, cap, "ERR EXISTS"); return;
    }
    jrn_capture(jrn, reg);
    memset(&clip, 0, sizeof(clip));
    snprintf(clip.id, sizeof(clip.id), "%s", lex_get(args, "id", ""));
    clip.duration = values[0]; clip.fps = (int)values[1]; clip.width = (int)values[2];
    clip.height = (int)values[3]; clip.bitrate = (int)values[4]; clip.quality = (int)values[5];
    if (reg_add_clip(reg, &clip) != ST_OK) { snprintf(out, cap, "ERR RANGE"); return; }
    snprintf(out, cap, "OK REGISTER id=%s clips=%d", clip.id, reg->clip_count);
}

void ops_update(Registry *reg, Journal *jrn, const Args *args, char out[], size_t cap) {
    int i, supplied[6], supplied_count = 0;
    int64_t values[6];
    char affected[MAX_PROJECTS][LEX_ID_CAP];
    int affected_count;
    Clip *clip, next;
    if (!lex_only(args, ID_FIELDS, 7) || !lex_has(args, "id")) {
        snprintf(out, cap, "ERR SYNTAX"); return;
    }
    if (!lex_is_id(lex_get(args, "id", ""))) { snprintf(out, cap, "ERR ARG"); return; }
    clip = reg_find_clip(reg, lex_get(args, "id", ""));
    if (clip == NULL) { snprintf(out, cap, "ERR NOT_FOUND"); return; }
    for (i = 0; i < 6; i++) if (lex_has(args, FIELDS[i])) supplied[supplied_count++] = i;
    if (supplied_count == 0) { snprintf(out, cap, "ERR SYNTAX"); return; }
    for (i = 0; i < supplied_count; i++) {
        int index = supplied[i];
        if (!lex_bounded(lex_get(args, FIELDS[index], ""), -1000000000000LL,
                         1000000000000LL, &values[index]) || !dom_valid_field(FIELDS[index], values[index])) {
            snprintf(out, cap, "ERR ARG"); return;
        }
    }
    affected_count = reg_projects_using(reg, clip->id, affected);
    jrn_capture(jrn, reg);
    next = *clip;
    for (i = 0; i < supplied_count; i++) {
        int index = supplied[i];
        if (index == 0) next.duration = values[index];
        if (index == 1) next.fps = (int)values[index];
        if (index == 2) next.width = (int)values[index];
        if (index == 3) next.height = (int)values[index];
        if (index == 4) next.bitrate = (int)values[index];
        if (index == 5) next.quality = (int)values[index];
    }
    *clip = next;
    reg_rebuild(reg, affected, affected_count);
    snprintf(out, cap, "OK UPDATE id=%s projects=%d", clip->id, affected_count);
}

void ops_remove(Registry *reg, Journal *jrn, const Args *args, char out[], size_t cap) {
    char affected[MAX_PROJECTS][LEX_ID_CAP];
    int affected_count;
    static const char *ONLY_ID[1] = {"id"};
    if (!lex_only(args, ONLY_ID, 1) || !lex_has(args, "id")) {
        snprintf(out, cap, "ERR SYNTAX"); return;
    }
    if (!lex_is_id(lex_get(args, "id", ""))) { snprintf(out, cap, "ERR ARG"); return; }
    if (reg_find_clip(reg, lex_get(args, "id", "")) == NULL) {
        snprintf(out, cap, "ERR NOT_FOUND"); return;
    }
    affected_count = reg_projects_using(reg, lex_get(args, "id", ""), affected);
    if (affected_count > 0) { snprintf(out, cap, "ERR IN_USE"); return; }
    jrn_capture(jrn, reg);
    reg_remove_clip(reg, lex_get(args, "id", ""));
    snprintf(out, cap, "OK REMOVE id=%s clips=%d", lex_get(args, "id", ""), reg->clip_count);
}

void ops_stitch(Registry *reg, Journal *jrn, const Args *args, char out[], size_t cap) {
    char ids[MAX_CLIP_IDS][LEX_ID_CAP];
    int count = 0, i;
    int64_t overlap;
    const char *mode;
    Project project;
    if (!lex_only(args, STITCH_FIELDS, 4)) { snprintf(out, cap, "ERR SYNTAX"); return; }
    for (i = 0; i < 4; i++) if (!lex_has(args, STITCH_FIELDS[i])) {
        snprintf(out, cap, "ERR SYNTAX"); return;
    }
    mode = lex_get(args, "mode", "");
    if (!lex_is_id(lex_get(args, "project", "")) ||
        (strcmp(mode, "cut") != 0 && strcmp(mode, "fade") != 0 && strcmp(mode, "wipe") != 0)) {
        snprintf(out, cap, "ERR ARG"); return;
    }
    if (!lex_bounded(lex_get(args, "overlap", ""), 0, 2000, &overlap) ||
        (strcmp(mode, "cut") == 0 && overlap != 0)) {
        snprintf(out, cap, "ERR ARG"); return;
    }
    if (lex_csv(lex_get(args, "clips", ""), ids, &count) != ST_OK || count < 2) {
        snprintf(out, cap, "ERR ARG"); return;
    }
    for (i = 0; i < count; i++) if (reg_find_clip(reg, ids[i]) == NULL) {
        snprintf(out, cap, "ERR NOT_FOUND"); return;
    }
    jrn_capture(jrn, reg);
    if (dom_assemble(lex_get(args, "project", ""), ids, count, mode, overlap, reg, &project) != ST_OK) {
        snprintf(out, cap, "ERR NOT_FOUND"); return;
    }
    if (reg_add_project(reg, &project) != ST_OK) { snprintf(out, cap, "ERR RANGE"); return; }
    snprintf(out, cap,
             "OK STITCH project=%s clips=%d total=%" PRId64 " smooth=%d mode=%s clamped=%d alerts=%s",
             project.id, count, project.total, project.smooth, mode, project.clamped, project.alerts);
}

void ops_inspect(Registry *reg, Journal *jrn, const Args *args, char out[], size_t cap) {
    static const char *FIELDS2[2] = {"clip", "project"};
    Clip *clip;
    Project *project;
    if (args->count == 0) {
        snprintf(out, cap, "HISTORY mutations=%d clips=%d projects=%d",
                 jrn_depth(jrn), reg->clip_count, reg->project_count);
        return;
    }
    if (!lex_only(args, FIELDS2, 2) || (lex_has(args, "clip") && lex_has(args, "project"))) {
        snprintf(out, cap, "ERR SYNTAX"); return;
    }
    if (lex_has(args, "clip")) {
        clip = reg_find_clip(reg, lex_get(args, "clip", ""));
        if (clip == NULL) snprintf(out, cap, "ERR NOT_FOUND");
        else met_render_clip(clip, out, cap);
        return;
    }
    project = reg_find_project(reg, lex_get(args, "project", ""));
    if (project == NULL) snprintf(out, cap, "ERR NOT_FOUND");
    else met_render_project(project, out, cap);
}

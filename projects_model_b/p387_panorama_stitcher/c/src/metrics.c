#include "common.h"

static int compare_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

static int64_t mean_int(const int64_t *values, int count) {
    if (count <= 0) {
        return 0;
    }
    int64_t total = 0;
    for (int i = 0; i < count; ++i) {
        total += values[i];
    }
    return dom_floor_div(total, (int64_t)count);
}

static int64_t median_int(int64_t *values, int count) {
    if (count <= 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(int64_t), compare_i64);
    int middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return dom_floor_div(values[middle - 1] + values[middle], 2);
}

static StatusCode report_frames(const Registry *registry, char *out, size_t capacity) {
    if (registry->frame_count == 0) {
        snprintf(out, capacity,
                 "OK REPORT scope=frames count=0 min_exposure=0 max_exposure=0 "
                 "mean_exposure=0 median_exposure=0 mean_tint=0 min_overlap=0");
        return ST_OK;
    }
    int64_t exposures[P387_MAX_FRAMES];
    int64_t min_exposure = registry->frames[0].exposure;
    int64_t max_exposure = registry->frames[0].exposure;
    int64_t min_overlap = registry->frames[0].overlap;
    int64_t total_tint = 0;
    for (int i = 0; i < registry->frame_count; ++i) {
        exposures[i] = registry->frames[i].exposure;
        total_tint += registry->frames[i].tint;
        if (registry->frames[i].exposure < min_exposure) {
            min_exposure = registry->frames[i].exposure;
        }
        if (registry->frames[i].exposure > max_exposure) {
            max_exposure = registry->frames[i].exposure;
        }
        if (registry->frames[i].overlap < min_overlap) {
            min_overlap = registry->frames[i].overlap;
        }
    }
    int64_t mean_exposure = mean_int(exposures, registry->frame_count);
    int64_t median_exposure = median_int(exposures, registry->frame_count);
    int64_t mean_tint = dom_floor_div(total_tint, (int64_t)registry->frame_count);
    snprintf(out, capacity,
             "OK REPORT scope=frames count=%d min_exposure=%" PRId64
             " max_exposure=%" PRId64 " mean_exposure=%" PRId64
             " median_exposure=%" PRId64 " mean_tint=%" PRId64 " min_overlap=%" PRId64,
             registry->frame_count, min_exposure, max_exposure, mean_exposure,
             median_exposure, mean_tint, min_overlap);
    return ST_OK;
}

static StatusCode report_projects(const Registry *registry, char *out, size_t capacity) {
    int64_t total_pixels = 0;
    int64_t total_quality = 0;
    for (int i = 0; i < registry->project_count; ++i) {
        total_pixels += registry->projects[i].pixels;
        total_quality += registry->projects[i].quality;
    }
    const Project *best = srch_best(registry->projects, registry->project_count);
    const char *best_id = best == NULL ? "-" : best->id;
    int64_t best_quality = best == NULL ? 0 : best->quality;
    int64_t mean_quality = registry->project_count == 0
                               ? 0
                               : total_quality / (int64_t)registry->project_count;
    snprintf(out, capacity,
             "OK REPORT scope=projects count=%d best=%s best_quality=%" PRId64
             " mean_quality=%" PRId64 " total_pixels=%" PRId64,
             registry->project_count, best_id, best_quality, mean_quality, total_pixels);
    return ST_OK;
}

static StatusCode report_project(const Registry *registry, const char *id, char *out,
                                 size_t capacity) {
    Project *project = reg_find_project((Registry *)registry, id);
    if (project == NULL) {
        return ST_NOT_FOUND;
    }
    int rank = srch_rank_of(registry->projects, registry->project_count, id);
    snprintf(out, capacity,
             "OK REPORT project=%s band=%s frames=%d width=%" PRId64 " height=%" PRId64
             " pixels=%" PRId64 " quality=%" PRId64 " grade=%s rank=%d",
             project->id, project->band, project->frame_count, project->width,
             project->height, project->pixels, project->quality, project->grade, rank);
    return ST_OK;
}

StatusCode met_report(const Args *args, const Registry *registry, char *out, size_t capacity) {
    for (int i = 0; i < args->count; ++i) {
        if (strcmp(args->items[i].key, "scope") != 0 &&
            strcmp(args->items[i].key, "project") != 0) {
            return ST_BAD_ARG;
        }
    }
    const Arg *project_arg = lex_find_arg(args, "project");
    if (project_arg != NULL) {
        if (lex_find_arg(args, "scope") != NULL || !lex_valid_tag(project_arg->value)) {
            return ST_BAD_ARG;
        }
        return report_project(registry, project_arg->value, out, capacity);
    }
    char scope[17] = "frames";
    const Arg *scope_arg = lex_find_arg(args, "scope");
    if (scope_arg != NULL) {
        if (strlen(scope_arg->value) >= sizeof(scope)) {
            return ST_BAD_ARG;
        }
        memcpy(scope, scope_arg->value, strlen(scope_arg->value) + 1);
        lex_lower(scope);
    }
    if (strcmp(scope, "frames") == 0) {
        return report_frames(registry, out, capacity);
    }
    if (strcmp(scope, "projects") == 0) {
        return report_projects(registry, out, capacity);
    }
    return ST_BAD_ARG;
}

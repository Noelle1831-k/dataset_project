#include "common.h"

static const char *dom_required(const Args *args, const char *key, CliError *err) {
    const char *value = args_get(args, key);
    if (value == NULL) {
        err_set(err, ST_ARG_REQUIRED, "missing %s", key);
    }
    return value;
}

bool dom_check(const Entity *entity, CliError *err) {
    bool ok = strlen(entity->id) >= 1 && strlen(entity->id) <= LEX_ID_MAX
              && entity->path[0] == '/'
              && entity->bytes >= 0 && entity->bytes <= LEX_BYTES_MAX
              && entity->files >= 0 && entity->files <= LEX_FILES_MAX
              && entity->depth >= 0 && entity->depth <= LEX_DEPTH_MAX
              && (strcmp(entity->status, "active") == 0
                  || strcmp(entity->status, "archived") == 0);
    if (!ok) {
        err_set(err, ST_RANGE, "entity invariant");
        return false;
    }
    return true;
}

bool dom_build(const Args *args, Entity *out, CliError *err) {
    const char *id;
    const char *path;
    const char *bytes;
    const char *files;
    const char *value;
    memset(out, 0, sizeof *out);
    id = dom_required(args, "id", err);
    if (id == NULL) {
        return false;
    }
    path = dom_required(args, "path", err);
    if (path == NULL) {
        return false;
    }
    bytes = dom_required(args, "bytes", err);
    if (bytes == NULL) {
        return false;
    }
    files = dom_required(args, "files", err);
    if (files == NULL) {
        return false;
    }
    if (!lex_id(id, out->id, err) || !lex_path(path, out->path, err)) {
        return false;
    }
    value = args_get(args, "tier");
    if (value != NULL) {
        if (!lex_tier(value, out->tier, err)) {
            return false;
        }
    } else {
        strcpy(out->tier, "misc");
    }
    if (!lex_int(bytes, "bytes", 0, LEX_BYTES_MAX, &out->bytes, err)) {
        return false;
    }
    if (!lex_int(files, "files", 0, LEX_FILES_MAX, &out->files, err)) {
        return false;
    }
    value = args_get(args, "depth");
    if (value != NULL) {
        if (!lex_int(value, "depth", 0, LEX_DEPTH_MAX, &out->depth, err)) {
            return false;
        }
    }
    value = args_get(args, "status");
    if (value != NULL) {
        if (!lex_status(value, out->status, err)) {
            return false;
        }
    } else {
        strcpy(out->status, "active");
    }
    return dom_check(out, err);
}

bool dom_update(const Entity *base, const Args *args, Entity *out, CliError *err) {
    const char *value;
    bool touched = false;
    int i;
    for (i = 0; i < args->count; ++i) {
        if (strcmp(args->keys[i], "id") != 0) {
            touched = true;
        }
    }
    if (!touched) {
        err_set(err, ST_ARG_REQUIRED, "nothing to update");
        return false;
    }
    *out = *base;
    value = args_get(args, "bytes");
    if (value != NULL && !lex_int(value, "bytes", 0, LEX_BYTES_MAX, &out->bytes, err)) {
        return false;
    }
    value = args_get(args, "files");
    if (value != NULL && !lex_int(value, "files", 0, LEX_FILES_MAX, &out->files, err)) {
        return false;
    }
    value = args_get(args, "depth");
    if (value != NULL && !lex_int(value, "depth", 0, LEX_DEPTH_MAX, &out->depth, err)) {
        return false;
    }
    value = args_get(args, "tier");
    if (value != NULL && !lex_tier(value, out->tier, err)) {
        return false;
    }
    value = args_get(args, "status");
    if (value != NULL && !lex_status(value, out->status, err)) {
        return false;
    }
    return dom_check(out, err);
}

int64_t dom_share_bp(int64_t bytes, int64_t total) {
    if (total <= 0) {
        return 0;
    }
    return (bytes * 10000) / total;
}

bool dom_is_archived(const Entity *entity) {
    return strcmp(entity->status, "archived") == 0;
}

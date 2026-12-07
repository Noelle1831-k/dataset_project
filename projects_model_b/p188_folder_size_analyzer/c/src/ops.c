#include "common.h"

static StatusCode ops_surface(const LineScan *scan,
                              const char *const *required, int nreq,
                              const char *const *optional, int nopt) {
    return lex_require_keys(scan, required, nreq, optional, nopt);
}

StatusCode ops_register(OperationEngine *engine, const LineScan *scan,
                        char *out, size_t cap) {
    static const char *const required[] = {"id", "size", "files"};
    static const char *const optional[] = {"parent"};
    StatusCode status = ops_surface(scan, required, 3, optional, 1);
    const char *fid;
    const char *parent;
    int64_t size = 0;
    int64_t files = 0;
    Folder folder;
    if (status != ST_OK) {
        return status;
    }
    fid = lex_arg(scan, "id")->value;
    parent = lex_arg_or(scan, "parent", "ROOT");
    if (!lex_valid_id(fid) ||
        !lex_decode_int(lex_arg(scan, "size")->value, 1000000000000LL, &size) ||
        !lex_decode_int(lex_arg(scan, "files")->value, 1000000000LL, &files)) {
        return ST_BAD_ARG;
    }
    if (strcmp(parent, "ROOT") != 0 && !lex_valid_id(parent)) {
        return ST_BAD_ARG;
    }
    if (reg_lookup(engine->registry, fid) != NULL) {
        return ST_EXISTS;
    }
    status = dom_check_linkage(engine->registry, fid, parent);
    if (status != ST_OK) {
        return status;
    }
    if (reg_count(engine->registry) >= MAX_FOLDERS) {
        return ST_CAPACITY;
    }
    dom_make_folder(&folder, fid, parent, size, files);
    reg_add(engine->registry, &folder);
    jrn_record_add(engine->journal, &folder);
    snprintf(out, cap, "OK REGISTER id=%s size=%" PRId64 " files=%" PRId64
             " total=%d", fid, size, files, reg_count(engine->registry));
    return ST_OK;
}

StatusCode ops_update(OperationEngine *engine, const LineScan *scan,
                      char *out, size_t cap) {
    static const char *const required[] = {"id", "size", "files"};
    StatusCode status = ops_surface(scan, required, 3, NULL, 0);
    const char *fid;
    int64_t size = 0;
    int64_t files = 0;
    Folder *folder;
    int64_t old_size;
    int64_t old_files;
    if (status != ST_OK) {
        return status;
    }
    fid = lex_arg(scan, "id")->value;
    if (!lex_valid_id(fid) ||
        !lex_decode_int(lex_arg(scan, "size")->value, 1000000000000LL, &size) ||
        !lex_decode_int(lex_arg(scan, "files")->value, 1000000000LL, &files)) {
        return ST_BAD_ARG;
    }
    folder = reg_lookup(engine->registry, fid);
    if (folder == NULL) {
        return ST_NOT_FOUND;
    }
    old_size = folder->size;
    old_files = folder->files;
    reg_update(engine->registry, fid, size, files);
    jrn_record_update(engine->journal, folder, old_size, old_files);
    snprintf(out, cap, "OK UPDATE id=%s size=%" PRId64 " files=%" PRId64
             " total=%d", fid, size, files, reg_count(engine->registry));
    return ST_OK;
}

StatusCode ops_remove(OperationEngine *engine, const LineScan *scan,
                      char *out, size_t cap) {
    static const char *const required[] = {"id"};
    StatusCode status = ops_surface(scan, required, 1, NULL, 0);
    const char *fid;
    const Folder *folder;
    Folder saved;
    if (status != ST_OK) {
        return status;
    }
    fid = lex_arg(scan, "id")->value;
    if (!lex_valid_id(fid)) {
        return ST_BAD_ARG;
    }
    folder = reg_lookup_const(engine->registry, fid);
    if (folder == NULL) {
        return ST_NOT_FOUND;
    }
    saved = *folder;
    reg_remove(engine->registry, fid);
    jrn_record_remove(engine->journal, &saved);
    snprintf(out, cap, "OK REMOVE id=%s remaining=%d", fid,
             reg_count(engine->registry));
    return ST_OK;
}

StatusCode ops_rollback(OperationEngine *engine, const LineScan *scan,
                        char *out, size_t cap) {
    static const char *const required[] = {"n"};
    StatusCode status = ops_surface(scan, required, 1, NULL, 0);
    int64_t steps = 0;
    if (status != ST_OK) {
        return status;
    }
    if (!lex_decode_int(lex_arg(scan, "n")->value, MAX_JOURNAL, &steps)) {
        return ST_BAD_ARG;
    }
    status = jrn_rollback(engine->journal, steps, engine->registry);
    if (status != ST_OK) {
        return status;
    }
    snprintf(out, cap, "OK ROLLBACK reverted=%" PRId64 " journal=%d",
             steps, jrn_length(engine->journal));
    return ST_OK;
}

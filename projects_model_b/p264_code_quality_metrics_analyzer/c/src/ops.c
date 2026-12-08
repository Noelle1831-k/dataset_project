#include "common.h"

StatusCode ops_register(Registry *registry, Journal *journal, const Project *project) {
    if (reg_find(registry, project->id) != NULL) {
        return ST_EXISTS;
    }
    jrn_record(journal, registry);
    return reg_add(registry, project);
}

StatusCode ops_update(Registry *registry, Journal *journal, const char *id,
                      const char *field_name, int64_t value) {
    Project *current = reg_find(registry, id);
    if (current == NULL) {
        return ST_NOT_FOUND;
    }
    Project updated = *current;
    dom_set_field(&updated, field_name, value);
    jrn_record(journal, registry);
    return reg_replace(registry, &updated);
}

StatusCode ops_remove(Registry *registry, Journal *journal, const char *id) {
    if (reg_find(registry, id) == NULL) {
        return ST_NOT_FOUND;
    }
    jrn_record(journal, registry);
    return reg_remove(registry, id);
}

StatusCode ops_rollback(Registry *registry, Journal *journal, int steps, int *applied) {
    Snapshot restore;
    *applied = jrn_undo(journal, steps, &restore);
    if (*applied == 0) {
        return ST_EMPTY;
    }
    StatusCode status = reg_restore(registry, &restore);
    snap_free(&restore);
    return status;
}

const char *ops_status_text(StatusCode status) {
    switch (status) {
    case ST_OK:
        return "OK";
    case ST_BAD_ARG:
        return "ERR BAD_ARGS";
    case ST_BAD_VALUE:
        return "ERR BAD_VALUE";
    case ST_NOT_FOUND:
        return "ERR NOT_FOUND";
    case ST_EXISTS:
        return "ERR EXISTS";
    case ST_EMPTY:
        return "ERR EMPTY";
    }
    return "ERR UNKNOWN";
}

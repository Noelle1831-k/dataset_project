#include "common.h"

static void prepare_change(Journal *journal, const Entry *prior, int existed) {
    jrn_record(journal, prior, existed);
}

StatusCode ops_add(Registry *registry, Journal *journal, const char *path,
                   int64_t size, const char *kind, int *alert) {
    if (reg_get(registry, path) != NULL) {
        return ST_EXISTS;
    }
    Entry entry;
    if (!dom_build(path, size, kind, &entry)) {
        return ST_BAD_ARG;
    }
    Entry prior;
    memset(&prior, 0, sizeof(prior));
    snprintf(prior.path, PATH_CAP, "%s", path);
    prepare_change(journal, &prior, 0);
    if (!reg_put(registry, &entry)) {
        return ST_BOUNDS;
    }
    *alert = dom_alert(&entry);
    return ST_OK;
}

StatusCode ops_update(Registry *registry, Journal *journal, const char *path,
                      int64_t size, int *alert) {
    Entry *old = reg_get(registry, path);
    if (old == NULL) {
        return ST_NOT_FOUND;
    }
    Entry entry;
    if (!dom_build(path, size, old->kind, &entry)) {
        return ST_BAD_ARG;
    }
    prepare_change(journal, old, 1);
    reg_put(registry, &entry);
    *alert = dom_alert(&entry);
    return ST_OK;
}

StatusCode ops_remove(Registry *registry, Journal *journal, const char *path) {
    Entry *old = reg_get(registry, path);
    if (old == NULL) {
        return ST_NOT_FOUND;
    }
    prepare_change(journal, old, 1);
    reg_remove(registry, path);
    return ST_OK;
}

int ops_rollback(Registry *registry, Journal *journal, int64_t steps) {
    if (jrn_depth(journal) == 0) {
        return -1;
    }
    return jrn_replay(registry, journal, steps);
}

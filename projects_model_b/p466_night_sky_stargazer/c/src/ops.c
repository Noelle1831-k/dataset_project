#include "common.h"

static void ops_copy_id(char *out, size_t cap, const char *id) {
    snprintf(out, cap, "%s", id);
}

StatusCode ops_register(Registry *registry, Journal *journal, char **args, int n,
                        char *out_id, size_t cap) {
    Celestial object;
    StatusCode status;
    if (n != 6) return ST_SYNTAX;
    status = dom_build(args, n, &object);
    if (status != ST_OK) return status;
    if (reg_contains(registry, object.id)) return ST_EXISTS;
    if (reg_count(registry) >= MAX_OBJECTS) return ST_CAPACITY;
    jrn_push(journal, registry);
    status = reg_add(registry, &object);
    if (status != ST_OK) return status;
    ops_copy_id(out_id, cap, object.id);
    return ST_OK;
}

StatusCode ops_update(Registry *registry, Journal *journal, char **args, int n,
                      char *out_id, size_t cap) {
    Celestial *current;
    Celestial updated;
    StatusCode status;
    if (n < 2) return ST_SYNTAX;
    current = reg_get(registry, args[0]);
    if (current == NULL) return ST_NOT_FOUND;
    status = dom_apply(current, args + 1, n - 1, &updated);
    if (status != ST_OK) return status;
    jrn_push(journal, registry);
    status = reg_replace(registry, &updated);
    if (status != ST_OK) return status;
    ops_copy_id(out_id, cap, updated.id);
    return ST_OK;
}

StatusCode ops_remove(Registry *registry, Journal *journal, char **args, int n,
                      char *out_id, size_t cap) {
    StatusCode status;
    if (n != 1) return ST_SYNTAX;
    if (!reg_contains(registry, args[0])) return ST_NOT_FOUND;
    jrn_push(journal, registry);
    status = reg_remove(registry, args[0]);
    if (status != ST_OK) return status;
    ops_copy_id(out_id, cap, args[0]);
    return ST_OK;
}

StatusCode ops_rollback(Registry *registry, Journal *journal, int steps) {
    Registry snapshot;
    StatusCode status = jrn_rollback(journal, steps, &snapshot);
    if (status != ST_OK) return status;
    if (steps > 0) reg_restore(registry, &snapshot);
    return ST_OK;
}

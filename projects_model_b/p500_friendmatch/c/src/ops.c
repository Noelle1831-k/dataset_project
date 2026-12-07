#include "common.h"
StatusCode ops_register(OpsContext *ctx, const char *pid, int age, const char *city, const StringList *list) {
    if (reg_find(ctx->reg, pid) != NULL) return ST_DUPLICATE;
    Profile profile;
    int status = dom_build_profile(&profile, pid, age, city, list);
    if (status != ST_OK) return (StatusCode)status;
    if (!reg_add(ctx->reg, &profile)) return ST_BAD_ARG;
    jrn_record(ctx->jrn, "REGISTER", pid, NULL);
    return ST_OK;
}
StatusCode ops_update(OpsContext *ctx, const char *pid, int age, const char *city, const StringList *list) {
    Profile *current = reg_find(ctx->reg, pid);
    if (current == NULL) return ST_NOT_FOUND;
    Profile profile;
    int status = dom_build_profile(&profile, pid, age, city, list);
    if (status != ST_OK) return (StatusCode)status;
    jrn_record(ctx->jrn, "UPDATE", pid, current);
    reg_replace(ctx->reg, &profile);
    return ST_OK;
}
StatusCode ops_remove(OpsContext *ctx, const char *pid) {
    Profile *current = reg_find(ctx->reg, pid);
    if (current == NULL || strcmp(current->status, "ACTIVE") != 0) return ST_NOT_FOUND;
    jrn_record(ctx->jrn, "REMOVE", pid, current);
    reg_remove(ctx->reg, pid);
    return ST_OK;
}
StatusCode ops_rollback(OpsContext *ctx, int steps, int *applied, int *remaining) {
    if (steps > jrn_depth(ctx->jrn)) return ST_EMPTY;
    JournalEntry entry;
    for (int index = 0; index < steps; index++) {
        if (!jrn_pop(ctx->jrn, &entry)) break;
        if (entry.has_before) reg_replace(ctx->reg, &entry.before);
        else reg_remove(ctx->reg, entry.pid);
    }
    *applied = steps;
    *remaining = jrn_depth(ctx->jrn);
    return ST_OK;
}

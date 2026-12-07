#include "common.h"

StatusCode ops_register(Registry *reg, Journal *journal, const char *id, const char *dest,
                        int64_t days, int64_t budget, int mode, Trip *out) {
    StatusCode status = ST_OK;
    Trip trip;
    if (reg_find(reg, id) != NULL) {
        return ST_DUP;
    }
    status = dom_build(id, dest, days, budget, mode, &trip);
    if (status != ST_OK) {
        return status;
    }
    jrn_record(journal, id, 0, NULL);
    status = reg_add(reg, &trip);
    if (status != ST_OK) {
        return status;
    }
    *out = trip;
    return ST_OK;
}

StatusCode ops_update(Registry *reg, Journal *journal, const char *id, int64_t days,
                      int64_t budget, Trip *out) {
    StatusCode status = ST_OK;
    Trip *found = reg_find(reg, id);
    Trip revised;
    Trip before;
    if (found == NULL) {
        return ST_NOT_FOUND;
    }
    if (found->mode != MODE_PLANNED) {
        return ST_POLICY;
    }
    before = *found;
    status = dom_build(id, found->dest, days, budget, found->mode, &revised);
    if (status != ST_OK) {
        return status;
    }
    jrn_record(journal, id, 1, &before);
    reg_put(reg, &revised);
    *out = revised;
    return ST_OK;
}

StatusCode ops_remove(Registry *reg, Journal *journal, const char *id, Trip *out) {
    Trip *found = reg_find(reg, id);
    Trip before;
    if (found == NULL) {
        return ST_NOT_FOUND;
    }
    if (found->mode != MODE_PLANNED) {
        return ST_POLICY;
    }
    before = *found;
    jrn_record(journal, id, 1, &before);
    reg_remove(reg, id);
    *out = before;
    return ST_OK;
}

StatusCode ops_rollback(Registry *reg, Journal *journal, int64_t count) {
    return jrn_rollback(journal, count, reg);
}

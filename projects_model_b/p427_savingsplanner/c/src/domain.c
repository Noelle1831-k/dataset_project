#include "common.h"

int64_t dom_scale_bp(int64_t funded, int64_t target)
{
    if (target <= 0) {
        return 0;
    }
    int64_t bp = (funded * BP_SCALE) / target;
    if (bp > BP_SCALE) {
        return BP_SCALE;
    }
    if (bp < 0) {
        return 0;
    }
    return bp;
}

int64_t dom_gap(int64_t funded, int64_t target)
{
    int64_t missing = target - funded;
    return missing > 0 ? missing : 0;
}

const char *dom_status(int64_t bp)
{
    if (bp >= BP_SCALE) {
        return "COMPLETE";
    }
    if (bp > 0) {
        return "ACTIVE";
    }
    return "IDLE";
}

StatusCode dom_validate_id(const char *value)
{
    size_t len = strlen(value);
    if (len == 0 || len > MAX_ID_LEN) {
        return ST_RANGE;
    }
    if (strchr(value, '=') != NULL || strchr(value, ',') != NULL) {
        return ST_SYNTAX;
    }
    return ST_OK;
}

StatusCode dom_validate_category(const char *value)
{
    size_t len = strlen(value);
    if (len == 0 || len > MAX_CATEGORY_LEN) {
        return ST_RANGE;
    }
    if (strchr(value, '=') != NULL) {
        return ST_SYNTAX;
    }
    return ST_OK;
}

StatusCode dom_validate_amount(int64_t value, bool allow_zero)
{
    if (value < 0 || (value == 0 && !allow_zero)) {
        return ST_RANGE;
    }
    if (value > MAX_AMOUNT) {
        return ST_RANGE;
    }
    return ST_OK;
}

StatusCode dom_validate_target(int64_t value)
{
    if (value <= 0 || value > MAX_TARGET) {
        return ST_RANGE;
    }
    return ST_OK;
}

StatusCode dom_validate_due(int64_t value)
{
    if (value < 0 || value > MAX_DUE_DAY) {
        return ST_RANGE;
    }
    return ST_OK;
}

StatusCode dom_validate_status(const char *value)
{
    if (strcmp(value, "COMPLETE") != 0 && strcmp(value, "ACTIVE") != 0 &&
        strcmp(value, "IDLE") != 0) {
        return ST_RANGE;
    }
    return ST_OK;
}

StatusCode dom_build_goal(const char *id, int64_t target, int64_t due, int64_t seq,
                          DomGoal *out)
{
    StatusCode status = dom_validate_id(id);
    if (status != ST_OK) {
        return status;
    }
    status = dom_validate_target(target);
    if (status != ST_OK) {
        return status;
    }
    status = dom_validate_due(due);
    if (status != ST_OK) {
        return status;
    }
    strcpy(out->id, id);
    out->target_cents = target;
    out->funded_cents = 0;
    out->due_day = due;
    out->seq = seq;
    return ST_OK;
}

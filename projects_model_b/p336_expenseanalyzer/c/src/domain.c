#include "common.h"

const char *dom_code_name(StatusCode code) {
    switch (code) {
        case ST_OK: return "OK";
        case ST_BAD_ARG: return "ARGS";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_SYNTAX: return "SYNTAX";
        case ST_DOMAIN: return "DOMAIN";
        case ST_CONFLICT: return "CONFLICT";
        case ST_LIMIT: return "LIMIT";
        case ST_ROLLBACK: return "ROLLBACK";
        default: return "DOMAIN";
    }
}

const char *dom_budget_status(int64_t total, int64_t budget) {
    if (budget <= 0) {
        return "UNSET";
    }
    if (total > budget) {
        return "OVER";
    }
    if (total == budget) {
        return "EXACT";
    }
    return "UNDER";
}

StatusCode dom_make_expense(const char *id, const char *category,
                            int64_t amount, int essential, Expense *out) {
    if (id == NULL || category == NULL) {
        return ST_DOMAIN;
    }
    if (essential != 0 && essential != 1) {
        return ST_DOMAIN;
    }
    snprintf(out->id, sizeof(out->id), "%s", id);
    snprintf(out->category, sizeof(out->category), "%s", category);
    out->amount = amount;
    out->essential = essential;
    return ST_OK;
}

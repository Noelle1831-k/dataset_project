#include "common.h"

const char *status_code(StatusCode status) {
    switch (status) {
        case ST_BAD_ARG: return "ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_RANGE: return "RANGE";
        case ST_EXISTS: return "EXISTS";
        case ST_SYNTAX: return "SYNTAX";
        default: return "ARG";
    }
}

void print_error(StatusCode status) {
    printf("ERR %s\n", status_code(status));
}

i64 dom_usage_bp(const Budget *budget) {
    return (budget->spent * 10000LL) / budget->limit;
}

BudgetState dom_state_for(i64 bp) {
    if (bp < UNDER_CEIL) {
        return STATE_UNDER;
    }
    if (bp <= NEAR_CEIL) {
        return STATE_NEAR;
    }
    return STATE_OVER;
}

const char *dom_state_name(BudgetState state) {
    if (state == STATE_UNDER) {
        return "UNDER";
    }
    if (state == STATE_NEAR) {
        return "NEAR";
    }
    return "OVER";
}

bool dom_parse_state(const char *text, BudgetState *state) {
    if (strcmp(text, "UNDER") == 0) {
        *state = STATE_UNDER;
        return true;
    }
    if (strcmp(text, "NEAR") == 0) {
        *state = STATE_NEAR;
        return true;
    }
    if (strcmp(text, "OVER") == 0) {
        *state = STATE_OVER;
        return true;
    }
    return false;
}

void dom_print_row(const Budget *budget) {
    i64 bp = dom_usage_bp(budget);
    printf("ROW id=%s cat=%s limit=%" PRId64 " spent=%" PRId64
           " usage_bp=%" PRId64 " status=%s\n",
           budget->id, budget->category, budget->limit, budget->spent, bp,
           dom_state_name(dom_state_for(bp)));
}

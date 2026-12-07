#include "common.h"

bool dom_valid_sku(const char *sku) {
    size_t length = strlen(sku);
    if (length == 0 || length > 16) {
        return false;
    }
    size_t index = 0;
    while (index < length) {
        char ch = sku[index];
        if (!(ch >= 'a' && ch <= 'z') && !(ch >= '0' && ch <= '9') && ch != '_') {
            return false;
        }
        index += 1;
    }
    return true;
}

int64_t dom_trunc_div(int64_t numerator, int64_t denominator) {
    if (denominator <= 0) {
        return 0;
    }
    if (numerator < 0) {
        return -(llabs(numerator) / denominator);
    }
    return numerator / denominator;
}

const char *dom_status_text(StatusCode code) {
    switch (code) {
    case ST_OK: return "OK";
    case ST_BAD_ARG: return "ARG";
    case ST_NOT_FOUND: return "NOT_FOUND";
    case ST_EMPTY: return "EMPTY";
    case ST_RANGE: return "RANGE";
    case ST_FUNDS: return "FUNDS";
    case ST_CAPACITY: return "CAPACITY";
    case ST_STATE: return "STATE";
    case ST_SYNTAX: return "SYNTAX";
    default: return "INTERNAL";
    }
}

void dom_init_state(StoreState *state, int64_t cash, int64_t capacity, int64_t staff) {
    memset(state, 0, sizeof(*state));
    state->ready = true;
    state->cash = cash;
    state->capacity = capacity;
    state->staff = staff;
}

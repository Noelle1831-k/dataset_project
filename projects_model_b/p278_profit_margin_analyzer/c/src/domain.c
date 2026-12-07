#include "common.h"

bool dom_valid_id(const char *id) {
    size_t length;
    if (id == NULL) {
        return false;
    }
    length = strlen(id);
    if (length == 0 || length > MAX_ID_LEN) {
        return false;
    }
    for (size_t i = 0; i < length; ++i) {
        if (!isalnum((unsigned char)id[i]) && id[i] != '_' && id[i] != '-') {
            return false;
        }
    }
    return true;
}

int64_t dom_trunc_div(int64_t numerator, int64_t denominator) {
    bool negative;
    int64_t quotient;
    if (denominator == 0) {
        return 0;
    }
    negative = (numerator < 0) != (denominator < 0);
    quotient = llabs(numerator) / llabs(denominator);
    return negative ? -quotient : quotient;
}

int64_t dom_margin_bps(int64_t revenue, int64_t cost) {
    if (revenue <= 0) {
        return 0;
    }
    return dom_trunc_div((revenue - cost) * MARGIN_SCALE, revenue);
}

void dom_format_pct(int64_t bps, char *buffer, size_t size) {
    snprintf(buffer, size, "%s%" PRId64 ".%02" PRId64,
             bps < 0 ? "-" : "", llabs(bps) / 100, llabs(bps) % 100);
}

const char *dom_grade(int64_t profit, int64_t bps) {
    if (profit < 0) {
        return "L";
    }
    if (bps >= STRONG_BPS) {
        return "A";
    }
    if (bps >= SOLID_BPS) {
        return "B";
    }
    if (bps >= FAIR_BPS) {
        return "C";
    }
    return "D";
}

const char *dom_alert(int64_t profit, int64_t bps) {
    if (profit < 0) {
        return "LOSS";
    }
    if (bps < FAIR_BPS) {
        return "THIN";
    }
    if (bps < SOLID_BPS) {
        return "FAIR";
    }
    if (bps < STRONG_BPS) {
        return "SOLID";
    }
    return "STRONG";
}

int64_t dom_profit(const Entity *entity) {
    return entity->revenue - entity->cost;
}

bool dom_build_entity(Entity *out, const char *id, int64_t revenue, int64_t cost) {
    if (out == NULL || !dom_valid_id(id)) {
        return false;
    }
    if (revenue < 0 || revenue > MAX_AMOUNT || cost < 0 || cost > MAX_AMOUNT) {
        return false;
    }
    memcpy(out->id, id, strlen(id) + 1);
    out->revenue = revenue;
    out->cost = cost;
    return true;
}

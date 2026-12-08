#include "common.h"

int64_t dom_trunc_div(int64_t numerator, int64_t denominator) {
    if (denominator == 0) {
        return 0;
    }
    int64_t magnitude = llabs(numerator) / llabs(denominator);
    if ((numerator < 0) != (denominator < 0)) {
        return -magnitude;
    }
    return magnitude;
}

bool dom_calc_sci(int64_t mantissa, int64_t exponent, int64_t *value) {
    if (llabs(mantissa) > MANTISSA_LIMIT) {
        return false;
    }
    if (exponent < -EXP_LIMIT || exponent > EXP_LIMIT) {
        return false;
    }
    int64_t result = 0;
    if (exponent >= 0) {
        int64_t scale = 1;
        for (int step = 0; step < exponent; step += 1) {
            scale *= 10;
        }
        if (llabs(mantissa) > VALUE_LIMIT / scale) {
            return false;
        }
        result = mantissa * scale;
    } else {
        int64_t scale = 1;
        for (int step = 0; step < -exponent; step += 1) {
            scale *= 10;
        }
        result = dom_trunc_div(mantissa, scale);
    }
    if (result > VALUE_LIMIT || result < -VALUE_LIMIT) {
        return false;
    }
    *value = result;
    return true;
}

bool dom_calc_pct(int64_t basis_points, int64_t *value) {
    if (basis_points < 0 || basis_points > BP_LIMIT) {
        return false;
    }
    *value = (PCT_BASE * basis_points) / BP_LIMIT;
    return true;
}

bool dom_calc_unit(int64_t amount, const char *unit, int64_t *value) {
    int64_t factor = 0;
    if (strcmp(unit, "M") == 0) {
        factor = 1000000;
    } else if (strcmp(unit, "CM") == 0) {
        factor = 10000;
    } else if (strcmp(unit, "MM") == 0) {
        factor = 1000;
    } else if (strcmp(unit, "KM") == 0) {
        factor = 1000000000;
    } else if (strcmp(unit, "IN") == 0) {
        factor = 25400;
    } else if (strcmp(unit, "FT") == 0) {
        factor = 304800;
    } else {
        return false;
    }
    if (llabs(amount) > VALUE_LIMIT / factor) {
        return false;
    }
    *value = amount * factor;
    return true;
}

void dom_make_record(Record *record, int64_t rid, const char *name, const char *kind, int64_t value) {
    memset(record, 0, sizeof(Record));
    record->rid = rid;
    snprintf(record->name, sizeof(record->name), "%s", name);
    snprintf(record->kind, sizeof(record->kind), "%s", kind);
    snprintf(record->status, sizeof(record->status), "%s", STATUS_ACTIVE);
    record->value = value;
    record->ops = 0;
    record->rev = 1;
    record->used = true;
}

void dom_touch(Record *record) {
    record->ops += 1;
    record->rev += 1;
}

bool dom_is_status(const char *status) {
    return strcmp(status, STATUS_ACTIVE) == 0 || strcmp(status, STATUS_ARCHIVED) == 0;
}

bool dom_is_kind(const char *kind) {
    return strcmp(kind, "RAW") == 0 || strcmp(kind, "SCI") == 0 ||
           strcmp(kind, "CONV") == 0 || strcmp(kind, "PCT") == 0;
}

void out_err(const char *code) {
    printf("ERR %s\n", code);
}

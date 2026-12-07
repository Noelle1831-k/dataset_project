#include "common.h"

static i64 magnitude(i64 value) {
    return value < 0 ? -value : value;
}

const char *dom_band(i64 value) {
    if (value == 0) return "ZERO";
    i64 size = magnitude(value);
    if (size <= 100) return "SMALL";
    if (size <= 10000) return "MEDIUM";
    return "LARGE";
}

StatusCode dom_div(i64 a, i64 b, i64 *out) {
    if (b == 0) return ST_MATH;
    i64 quotient = magnitude(a) / magnitude(b);
    if ((a < 0) != (b < 0)) quotient = -quotient;
    *out = quotient;
    return ST_OK;
}

StatusCode dom_mod(i64 a, i64 b, i64 *out) {
    i64 quotient = 0;
    StatusCode status = dom_div(a, b, &quotient);
    if (status != ST_OK) return status;
    *out = a - quotient * b;
    return ST_OK;
}

StatusCode dom_mul(i64 a, i64 b, i64 *out) {
    if (a != 0 && b != 0 && magnitude(a) > MAX_VALUE / magnitude(b)) {
        return ST_RANGE;
    }
    i64 value = a * b;
    if (magnitude(value) > MAX_VALUE) return ST_RANGE;
    *out = value;
    return ST_OK;
}

StatusCode dom_isqrt(i64 n, i64 *out) {
    if (n < 0) return ST_MATH;
    i64 low = 0;
    i64 high = n < 2000000 ? n : 2000000;
    while (low <= high) {
        i64 mid = low + (high - low) / 2;
        if (mid * mid <= n) low = mid + 1;
        else high = mid - 1;
    }
    *out = high;
    return ST_OK;
}

StatusCode dom_pow(i64 base, i64 exponent, i64 *out) {
    if (exponent < 0 || exponent > 12) return ST_RANGE;
    i64 result = 1;
    for (i64 step = 0; step < exponent; ++step) {
        StatusCode status = dom_mul(result, base, &result);
        if (status != ST_OK) return status;
    }
    *out = result;
    return ST_OK;
}

StatusCode dom_log10(i64 n, i64 *out) {
    if (n <= 0) return ST_MATH;
    i64 count = 0;
    while (n >= 10) {
        n /= 10;
        count += 1;
    }
    *out = count;
    return ST_OK;
}

StatusCode dom_exp2(i64 n, i64 *out) {
    if (n < 0 || n > 30) return ST_RANGE;
    *out = INT64_C(1) << n;
    return ST_OK;
}

static i64 sin_series(i64 degrees) {
    i64 x = degrees * 17453;
    i64 x2 = (x * x) / SCALE;
    i64 term = x;
    i64 total = x;
    i64 sign = -1;
    for (i64 k = 1; k < 7; ++k) {
        i64 size = (magnitude(term) * x2) / SCALE;
        term = size / ((2 * k) * (2 * k + 1));
        total += sign * term;
        sign = -sign;
    }
    return total;
}

i64 dom_sin_deg(i64 degrees) {
    i64 angle = degrees % 360;
    if (angle < 0) angle += 360;
    i64 value = 0;
    bool negative = false;
    if (angle <= 90) {
        value = sin_series(angle);
    } else if (angle <= 180) {
        value = sin_series(180 - angle);
    } else if (angle <= 270) {
        value = sin_series(angle - 180);
        negative = true;
    } else {
        value = sin_series(360 - angle);
        negative = true;
    }
    return negative ? -value : value;
}

i64 dom_cos_deg(i64 degrees) {
    return dom_sin_deg(degrees + 90);
}

void dom_build_calc(const char *calc_id, const char *expr, i64 value, Calculation *out) {
    memset(out, 0, sizeof(*out));
    snprintf(out->calc_id, MAX_ID, "%s", calc_id);
    snprintf(out->expr, MAX_EXPR, "%s", expr);
    out->value = value;
    snprintf(out->band, sizeof(out->band), "%s", dom_band(value));
}

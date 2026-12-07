#include "common.h"

int64_t dom_clamp(int64_t value, int64_t low, int64_t high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}

int64_t dom_div(int64_t numerator, int64_t denominator) {
    if (numerator >= 0) {
        return numerator / denominator;
    }
    return -((-numerator) / denominator);
}

bool dom_between(int64_t value, int64_t low, int64_t high) {
    return value >= low && value <= high;
}

const char *dom_verdict(int64_t score) {
    if (score >= SHARP_AT) {
        return "SHARP";
    }
    if (score >= CLEAR_AT) {
        return "CLEAR";
    }
    if (score >= SOFT_AT) {
        return "SOFT";
    }
    return "BLURRY";
}

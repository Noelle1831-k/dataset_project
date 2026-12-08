#include "common.h"

bool dom_in_range(int64_t value, int64_t low, int64_t high) {
    return value >= low && value <= high;
}

int64_t dom_clamp(int64_t value, int64_t low, int64_t high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}

int64_t dom_floor_div(int64_t value, int64_t divisor) {
    if (divisor <= 0) {
        return 0;
    }
    if (value >= 0) {
        return value / divisor;
    }
    return -(((-value) + divisor - 1) / divisor);
}

const char *dom_grade(int64_t quality) {
    if (quality >= 8000) {
        return "PRISTINE";
    }
    if (quality >= 6000) {
        return "GOOD";
    }
    if (quality >= 3000) {
        return "FAIR";
    }
    return "POOR";
}

int64_t dom_mode_factor(const char *mode) {
    if (strcmp(mode, "wide") == 0) {
        return 120;
    }
    if (strcmp(mode, "crop") == 0) {
        return 85;
    }
    return 100;
}

const char *dom_mode_band(const char *mode) {
    if (strcmp(mode, "wide") == 0) {
        return "WIDE";
    }
    if (strcmp(mode, "crop") == 0) {
        return "CROP";
    }
    return "STRIP";
}

bool dom_valid_mode(const char *mode) {
    return strcmp(mode, "linear") == 0 || strcmp(mode, "wide") == 0 ||
           strcmp(mode, "crop") == 0;
}

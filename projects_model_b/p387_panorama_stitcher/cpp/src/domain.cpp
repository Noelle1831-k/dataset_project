#include "common.hpp"

namespace engine {

bool inRange(i64 value, i64 low, i64 high) {
    return value >= low && value <= high;
}

i64 clampValue(i64 value, i64 low, i64 high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}

i64 floorDiv(i64 value, i64 divisor) {
    if (divisor <= 0) {
        return 0;
    }
    if (value >= 0) {
        return value / divisor;
    }
    return -(((-value) + divisor - 1) / divisor);
}

std::string gradeFor(i64 quality) {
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

i64 modeFactor(const std::string& mode) {
    if (mode == "wide") {
        return 120;
    }
    if (mode == "crop") {
        return 85;
    }
    return 100;
}

std::string modeBand(const std::string& mode) {
    if (mode == "wide") {
        return "WIDE";
    }
    if (mode == "crop") {
        return "CROP";
    }
    return "STRIP";
}

bool validMode(const std::string& mode) {
    return mode == "linear" || mode == "wide" || mode == "crop";
}

} // namespace engine

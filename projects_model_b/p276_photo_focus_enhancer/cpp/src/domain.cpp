#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

i64 clamp_value(i64 value, i64 low, i64 high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}

i64 div_trunc(i64 numerator, i64 denominator) {
    if (numerator >= 0) {
        return numerator / denominator;
    }
    return -((-numerator) / denominator);
}

string verdict_of(i64 score) {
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

}  // namespace engine

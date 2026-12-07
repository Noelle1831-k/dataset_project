#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine {
static i64 magnitude(i64 value) {
    return value < 0 ? -value : value;
}

string bandOf(i64 value) {
    if (value == 0) return "ZERO";
    i64 size = magnitude(value);
    if (size <= 100) return "SMALL";
    if (size <= 10000) return "MEDIUM";
    return "LARGE";
}

i64 truncDiv(i64 a, i64 b) {
    if (b == 0) throw EngineError("MATH");
    i64 quotient = magnitude(a) / magnitude(b);
    return ((a < 0) != (b < 0)) ? -quotient : quotient;
}

i64 truncMod(i64 a, i64 b) {
    return a - truncDiv(a, b) * b;
}

i64 isqrt(i64 n) {
    if (n < 0) throw EngineError("MATH");
    i64 low = 0;
    i64 high = min<i64>(n, 2000000);
    while (low <= high) {
        i64 mid = low + (high - low) / 2;
        if (mid * mid <= n) low = mid + 1;
        else high = mid - 1;
    }
    return high;
}

i64 powInt(i64 base, i64 exponent) {
    if (exponent < 0 || exponent > 12) throw EngineError("RANGE");
    i64 result = 1;
    for (i64 step = 0; step < exponent; ++step) {
        if (result != 0 && magnitude(base) > MAX_VALUE / magnitude(result)) {
            throw EngineError("RANGE");
        }
        result *= base;
    }
    return result;
}

i64 log10Floor(i64 n) {
    if (n <= 0) throw EngineError("MATH");
    i64 value = n;
    i64 count = 0;
    while (value >= 10) {
        value /= 10;
        ++count;
    }
    return count;
}

i64 exp2(i64 n) {
    if (n < 0 || n > 30) throw EngineError("RANGE");
    return static_cast<i64>(1) << n;
}

i64 sinSeries(i64 degrees) {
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

i64 sinDeg(i64 degrees) {
    i64 angle = degrees % 360;
    if (angle < 0) angle += 360;
    i64 value = 0;
    bool negative = false;
    if (angle <= 90) {
        value = sinSeries(angle);
    } else if (angle <= 180) {
        value = sinSeries(180 - angle);
    } else if (angle <= 270) {
        value = sinSeries(angle - 180);
        negative = true;
    } else {
        value = sinSeries(360 - angle);
        negative = true;
    }
    return negative ? -value : value;
}

i64 cosDeg(i64 degrees) {
    return sinDeg(degrees + 90);
}

Calculation buildCalculation(const string &calcId, const string &expr, i64 value) {
    return Calculation{calcId, expr, value, bandOf(value)};
}
}  // namespace engine

#include "common.hpp"

using namespace std;

namespace engine {

i64 isqrt(i64 value) {
    if (value <= 0) {
        return 0;
    }
    if (value < 4) {
        return 1;
    }
    i64 guess = value / 2;
    for (;;) {
        i64 next = (guess + value / guess) / 2;
        if (next >= guess) {
            return guess;
        }
        guess = next;
    }
}

i64 truncDiv(i64 numerator, i64 denominator) {
    if (denominator == 0) {
        return 0;
    }
    bool negative = (numerator < 0) != (denominator < 0);
    i64 quotient = (numerator < 0 ? -numerator : numerator) /
                   (denominator < 0 ? -denominator : denominator);
    return negative ? -quotient : quotient;
}

vector<pair<i64, i64>> pairedSeries(const Registry &reg, const string &left,
                                    const string &right) {
    vector<pair<i64, i64>> series;
    vector<Observation> rows = reg.rows();
    for (size_t index = 0; index < rows.size(); ++index) {
        map<string, i64>::const_iterator x = rows[index].values.find(left);
        map<string, i64>::const_iterator y = rows[index].values.find(right);
        if (x != rows[index].values.end() && y != rows[index].values.end()) {
            series.push_back(make_pair(x->second, y->second));
        }
    }
    return series;
}

CorrResult correlate(const Registry &reg, const string &left,
                     const string &right) {
    if (left == right) {
        throw CliError("ARG");
    }
    vector<string> names = reg.variables();
    if (find(names.begin(), names.end(), left) == names.end()) {
        throw CliError("NO_VAR");
    }
    if (find(names.begin(), names.end(), right) == names.end()) {
        throw CliError("NO_VAR");
    }
    vector<pair<i64, i64>> series = pairedSeries(reg, left, right);
    if (series.size() < 2) {
        throw CliError("INSUFFICIENT");
    }
    i64 n = static_cast<i64>(series.size());
    i64 sx = 0;
    i64 sy = 0;
    i64 sxx = 0;
    i64 syy = 0;
    i64 sxy = 0;
    for (size_t index = 0; index < series.size(); ++index) {
        i64 x = series[index].first;
        i64 y = series[index].second;
        sx += x;
        sy += y;
        sxx += x * x;
        syy += y * y;
        sxy += x * y;
    }
    i64 varX = n * sxx - sx * sx;
    i64 varY = n * syy - sy * sy;
    if (varX <= 0 || varY <= 0) {
        throw CliError("DEGENERATE");
    }
    i64 rootX = isqrt(varX);
    i64 rootY = isqrt(varY);
    if (rootX == 0 || rootY == 0) {
        throw CliError("DEGENERATE");
    }
    i64 numerator = n * sxy - sx * sy;
    i64 denominator = rootX * rootY;
    i64 magnitudeBp = (numerator < 0 ? -numerator : numerator) * 10000 / denominator;
    if (magnitudeBp > 10000) {
        magnitudeBp = 10000;
    }
    CorrResult entry;
    entry.a = left;
    entry.b = right;
    entry.n = n;
    entry.rBp = numerator < 0 ? -magnitudeBp : magnitudeBp;
    entry.klass = classify(entry.rBp);
    return entry;
}

vector<CorrResult> rankPairs(const Registry &reg, int k) {
    vector<string> names = reg.variables();
    vector<CorrResult> scored;
    for (size_t i = 0; i < names.size(); ++i) {
        for (size_t j = i + 1; j < names.size(); ++j) {
            try {
                CorrResult entry = correlate(reg, names[i], names[j]);
                scored.push_back(entry);
            } catch (const CliError &) {
                continue;
            }
        }
    }
    sort(scored.begin(), scored.end(), [](const CorrResult &left, const CorrResult &right) {
        i64 leftMag = magnitude(left.rBp);
        i64 rightMag = magnitude(right.rBp);
        if (leftMag != rightMag) {
            return leftMag > rightMag;
        }
        if (left.rBp != right.rBp) {
            return left.rBp > right.rBp;
        }
        if (left.a != right.a) {
            return left.a < right.a;
        }
        return left.b < right.b;
    });
    if (static_cast<int>(scored.size()) > k) {
        scored.resize(static_cast<size_t>(k));
    }
    return scored;
}

}  // namespace engine

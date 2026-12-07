#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::roundDiv(i64 numerator, i64 denominator) {
    if (denominator == 0) {
        return 0;
    }
    i64 sign = numerator < 0 ? -1 : 1;
    i64 magnitude = llabs(numerator);
    i64 base = denominator > 0 ? denominator : -denominator;
    return sign * ((magnitude + base / 2) / base);
}

i64 engine::pearsonBasis(const vector<i64> &left, const vector<i64> &right) {
    i64 count = static_cast<i64>(min(left.size(), right.size()));
    i64 sumX = 0;
    i64 sumY = 0;
    i64 sumXX = 0;
    i64 sumYY = 0;
    i64 sumXY = 0;
    for (i64 index = 0; index < count; index += 1) {
        i64 x = left[static_cast<size_t>(index)];
        i64 y = right[static_cast<size_t>(index)];
        sumX += x;
        sumY += y;
        sumXX += x * x;
        sumYY += y * y;
        sumXY += x * y;
    }
    i64 numerator = count * sumXY - sumX * sumY;
    i64 denX = count * sumXX - sumX * sumX;
    i64 denY = count * sumYY - sumY * sumY;
    if (denX <= 0 || denY <= 0) {
        throw ProtocolError("ZERO_VAR");
    }
    double ratio = static_cast<double>(numerator) /
                   sqrt(static_cast<double>(denX) * static_cast<double>(denY));
    i64 magnitude = static_cast<i64>(fabs(ratio) * 10000.0 + 0.5);
    if (magnitude > 10000) {
        magnitude = 10000;
    }
    return ratio >= 0.0 ? magnitude : -magnitude;
}

vector<i64> engine::midRanks(const vector<i64> &values) {
    vector<pair<i64, i64>> ordered;
    for (size_t index = 0; index < values.size(); index += 1) {
        ordered.push_back(make_pair(values[index], static_cast<i64>(index)));
    }
    sort(ordered.begin(), ordered.end());
    vector<i64> doubled(values.size(), 0);
    size_t cursor = 0;
    while (cursor < ordered.size()) {
        size_t endpoint = cursor;
        while (endpoint + 1 < ordered.size() &&
               ordered[endpoint + 1].first == ordered[cursor].first) {
            endpoint += 1;
        }
        i64 size = static_cast<i64>(endpoint - cursor + 1);
        i64 positionSum = (static_cast<i64>(cursor) + 1 +
                           static_cast<i64>(endpoint) + 1) * size / 2;
        i64 midrank = 2 * positionSum / size;
        for (size_t slot = cursor; slot <= endpoint; slot += 1) {
            doubled[static_cast<size_t>(ordered[slot].second)] = midrank;
        }
        cursor = endpoint + 1;
    }
    return doubled;
}

i64 engine::spearmanBasis(const vector<i64> &left, const vector<i64> &right) {
    i64 count = static_cast<i64>(min(left.size(), right.size()));
    vector<i64> leftPrefix(left.begin(), left.begin() + static_cast<size_t>(count));
    vector<i64> rightPrefix(right.begin(), right.begin() + static_cast<size_t>(count));
    vector<i64> leftRank = midRanks(leftPrefix);
    vector<i64> rightRank = midRanks(rightPrefix);
    i64 leftMin = leftRank[0];
    i64 leftMax = leftRank[0];
    i64 rightMin = rightRank[0];
    i64 rightMax = rightRank[0];
    for (i64 index = 1; index < count; index += 1) {
        leftMin = min(leftMin, leftRank[static_cast<size_t>(index)]);
        leftMax = max(leftMax, leftRank[static_cast<size_t>(index)]);
        rightMin = min(rightMin, rightRank[static_cast<size_t>(index)]);
        rightMax = max(rightMax, rightRank[static_cast<size_t>(index)]);
    }
    if (leftMin == leftMax || rightMin == rightMax) {
        throw ProtocolError("ZERO_VAR");
    }
    i64 sumHalf = 0;
    for (i64 index = 0; index < count; index += 1) {
        i64 delta = leftRank[static_cast<size_t>(index)] -
                    rightRank[static_cast<size_t>(index)];
        sumHalf += delta * delta;
    }
    i64 denominator = count * (count * count - 1);
    i64 numerator = 2 * denominator - 3 * sumHalf;
    i64 basis = roundDiv(numerator * 10000, 2 * denominator);
    return max<i64>(-10000, min<i64>(10000, basis));
}

i64 engine::correlateBasis(const vector<i64> &left, const vector<i64> &right,
                           const string &method) {
    if (min(left.size(), right.size()) < 3) {
        throw ProtocolError("SAMPLE");
    }
    if (method == "spearman") {
        return spearmanBasis(left, right);
    }
    return pearsonBasis(left, right);
}

static i64 percentile(const vector<i64> &ordered, i64 percent) {
    i64 count = static_cast<i64>(ordered.size());
    i64 position = (percent * count + 99) / 100;
    position = max<i64>(1, min<i64>(count, position));
    return ordered[static_cast<size_t>(position - 1)];
}

SampleStats engine::describeSamples(const vector<i64> &values) {
    SampleStats stats;
    stats.n = static_cast<i64>(values.size());
    if (values.empty()) {
        return stats;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    for (i64 value : ordered) {
        stats.sum += value;
    }
    stats.min_value = ordered.front();
    stats.max_value = ordered.back();
    stats.mean_bp = roundDiv(stats.sum * 10000, stats.n);
    if (stats.n % 2 == 1) {
        stats.median_bp = ordered[static_cast<size_t>(stats.n / 2)] * 10000;
    } else {
        stats.median_bp = (ordered[static_cast<size_t>(stats.n / 2 - 1)] +
                           ordered[static_cast<size_t>(stats.n / 2)]) * 5000;
    }
    stats.p25_bp = percentile(ordered, 25) * 10000;
    stats.p75_bp = percentile(ordered, 75) * 10000;
    return stats;
}

string engine::formatCorrelation(const Series &left, const Series &right,
                                 const string &method, i64 coeff) {
    i64 count = static_cast<i64>(min(left.samples.size(), right.samples.size()));
    return "OK CORRELATE a=" + left.ident + " b=" + right.ident +
           " method=" + method + " n=" + to_string(count) +
           " coeff=" + to_string(coeff) +
           " strength=" + classifyStrength(coeff) +
           " direction=" + coefficientDirection(coeff);
}

string engine::formatRankRow(i64 position, const string &ident, i64 coeff) {
    return to_string(position) + " id=" + ident + " coeff=" + to_string(coeff) +
           " strength=" + classifyStrength(coeff);
}

string engine::formatReport(const Series &series) {
    SampleStats stats = describeSamples(series.samples);
    return "OK REPORT id=" + series.ident + " name=" + series.name +
           " group=" + series.group + " n=" + to_string(stats.n) +
           " sum=" + to_string(stats.sum) +
           " min=" + to_string(stats.min_value) +
           " max=" + to_string(stats.max_value) +
           " mean_bp=" + to_string(stats.mean_bp) +
           " median_bp=" + to_string(stats.median_bp) +
           " p25_bp=" + to_string(stats.p25_bp) +
           " p75_bp=" + to_string(stats.p75_bp);
}

vector<string> engine::renderRankings(const Series &anchor,
                                      const string &method,
                                      const vector<RankRow> &rows) {
    vector<string> lines;
    lines.push_back("OK RANK anchor=" + anchor.ident + " method=" + method +
                    " count=" + to_string(rows.size()));
    for (size_t index = 0; index < rows.size(); index += 1) {
        lines.push_back(formatRankRow(static_cast<i64>(index) + 1,
                                      rows[index].ident, rows[index].coeff));
    }
    return lines;
}

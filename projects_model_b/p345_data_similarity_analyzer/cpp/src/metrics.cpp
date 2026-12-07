#include "common.hpp"
using namespace std;
namespace engine {
i64 Jaccard(const Dataset& left, const Dataset& right) {
    i64 inter = IntersectionSize(left, right);
    i64 unionSize = static_cast<i64>(left.tokens.size()) +
        static_cast<i64>(right.tokens.size()) - inter;
    if (unionSize == 0) {
        return kScale;
    }
    return (inter * kScale) / unionSize;
}
static i64 IntegerSqrt(i64 value) {
    i64 low = 0;
    i64 high = 10000;
    while (low <= high) {
        i64 mid = (low + high) / 2;
        if (mid * mid <= value) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return low - 1;
}
i64 Cosine(const Dataset& left, const Dataset& right) {
    i64 inter = IntersectionSize(left, right);
    if (inter == 0 || left.tokens.empty() || right.tokens.empty()) {
        return 0;
    }
    i64 numerator = static_cast<i64>(kScale) * kScale * inter * inter;
    i64 denominator = static_cast<i64>(left.tokens.size()) *
        static_cast<i64>(right.tokens.size());
    return IntegerSqrt(numerator / denominator);
}
i64 Similarity(const Dataset& left, const Dataset& right, const string& metric) {
    return metric == "cosine" ? Cosine(left, right) : Jaccard(left, right);
}
Summary Summarize(const vector<i64>& scores) {
    vector<i64> ordered = scores;
    sort(ordered.begin(), ordered.end());
    int count = static_cast<int>(ordered.size());
    if (count == 0) {
        return Summary{0, 0, 0, 0, 0};
    }
    i64 total = 0;
    for (i64 value : ordered) {
        total += value;
    }
    i64 mean = total / count;
    i64 median = 0;
    if (count % 2 == 1) {
        median = ordered[static_cast<size_t>(count / 2)];
    } else {
        median = (ordered[static_cast<size_t>(count / 2 - 1)] +
                  ordered[static_cast<size_t>(count / 2)]) / 2;
    }
    int rank = (90 * count + 99) / 100;
    i64 p90 = ordered[static_cast<size_t>(rank - 1)];
    int outliers = 0;
    for (i64 value : ordered) {
        if (value + 2000 < mean) {
            outliers += 1;
        }
    }
    return Summary{count, mean, median, p90, outliers};
}
}

#include "app.hpp"

long long truncDiv(long long numer, long long denom) {
    if (denom <= 0) {
        return 0;
    }
    if (numer >= 0) {
        return numer / denom;
    }
    return -((-numer) / denom);
}

std::vector<int> sortValues(const std::vector<int> &values) {
    std::vector<int> copy = values;
    std::sort(copy.begin(), copy.end());
    return copy;
}

int medianOf(const std::vector<int> &values) {
    std::size_t n = values.size();
    if (n == 0) {
        return 0;
    }
    std::size_t mid = n / 2;
    if (n % 2 == 1) {
        return values[mid];
    }
    long long sum = static_cast<long long>(values[mid - 1]) + static_cast<long long>(values[mid]);
    return static_cast<int>(truncDiv(sum, 2));
}

int percentileAt(const std::vector<int> &values, int percent) {
    std::size_t n = values.size();
    if (n == 0) {
        return 0;
    }
    long long span = static_cast<long long>(n - 1) * percent;
    long long index = span / 100;
    if (index < 0) {
        index = 0;
    }
    if (index > static_cast<long long>(n - 1)) {
        index = static_cast<long long>(n - 1);
    }
    return values[static_cast<std::size_t>(index)];
}

static bool anomalyLess(const Anomaly &left, const Anomaly &right) {
    if (left.score != right.score) {
        return left.score > right.score;
    }
    return left.id < right.id;
}

std::vector<Anomaly> rankScores(std::vector<Anomaly> entries, std::size_t limit) {
    std::sort(entries.begin(), entries.end(), anomalyLess);
    if (limit > entries.size()) {
        limit = entries.size();
    }
    entries.resize(limit);
    return entries;
}

long long scoreOf(long long deviation, int denominator) {
    int base = denominator > 0 ? denominator : 1;
    return (deviation * 1000LL) / static_cast<long long>(base);
}

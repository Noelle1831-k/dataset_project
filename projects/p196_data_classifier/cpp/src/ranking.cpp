#include "app.hpp"

#include <algorithm>

std::vector<Neighbor> nearest(const std::vector<Neighbor> &neighbors, int limit) {
    std::vector<Neighbor> ordered = neighbors;
    std::sort(ordered.begin(), ordered.end(), [](const Neighbor &left, const Neighbor &right) {
        if (left.distance != right.distance) {
            return left.distance < right.distance;
        }
        return left.sampleId < right.sampleId;
    });
    if (limit <= 0) {
        return {};
    }
    if (static_cast<std::size_t>(limit) >= ordered.size()) {
        return ordered;
    }
    ordered.resize(static_cast<std::size_t>(limit));
    return ordered;
}

std::vector<ClassMetric> rankClasses(const std::vector<ClassMetric> &metrics) {
    std::vector<ClassMetric> ranked = metrics;
    std::sort(ranked.begin(), ranked.end(), [](const ClassMetric &left, const ClassMetric &right) {
        if (left.precision != right.precision) {
            return left.precision > right.precision;
        }
        if (left.support != right.support) {
            return left.support > right.support;
        }
        return left.label < right.label;
    });
    return ranked;
}

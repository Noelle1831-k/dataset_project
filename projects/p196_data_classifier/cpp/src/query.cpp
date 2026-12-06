#include "app.hpp"

#include <algorithm>

long long squaredDistance(const std::vector<int> &left, const std::vector<int> &right) {
    long long total = 0;
    for (std::size_t i = 0; i < left.size(); i += 1) {
        long long diff = static_cast<long long>(left[i]) - static_cast<long long>(right[i]);
        total += diff * diff;
    }
    return total;
}

std::vector<Neighbor> buildNeighbors(const Dataset &dataset, const std::vector<int> &features,
                                     const std::string *excludeId) {
    std::vector<Neighbor> neighbors;
    std::vector<const Sample *> rows = sampleList(dataset);
    for (std::size_t i = 0; i < rows.size(); i += 1) {
        const Sample *sample = rows[i];
        if (excludeId != nullptr && sample->sampleId == *excludeId) {
            continue;
        }
        Neighbor neighbor;
        neighbor.distance = squaredDistance(features, sample->features);
        neighbor.sampleId = sample->sampleId;
        neighbor.label = sample->label;
        neighbors.push_back(neighbor);
    }
    return neighbors;
}

std::vector<Neighbor> selectNeighbors(const Dataset &dataset, const std::vector<int> &features,
                                      const std::string *excludeId) {
    std::vector<Neighbor> neighbors = buildNeighbors(dataset, features, excludeId);
    return nearest(neighbors, dataset.modelK);
}

VoteResult vote(const std::vector<Neighbor> &selected) {
    VoteResult result;
    result.valid = !selected.empty();
    result.label = -1;
    result.confidence = 0;
    result.meanDistance = 0;
    if (!result.valid) {
        return result;
    }
    std::map<int, int> counts;
    std::map<int, long long> sums;
    for (std::size_t i = 0; i < selected.size(); i += 1) {
        counts[selected[i].label] += 1;
        sums[selected[i].label] += selected[i].distance;
    }
    int bestCount = -1;
    for (std::map<int, int>::iterator it = counts.begin(); it != counts.end(); ++it) {
        if (it->second > bestCount) {
            bestCount = it->second;
            result.label = it->first;
        }
    }
    int votes = counts[result.label];
    long long distanceSum = sums[result.label];
    result.confidence = static_cast<long long>(votes) * 10000LL /
                        static_cast<long long>(selected.size());
    result.meanDistance = distanceSum / static_cast<long long>(votes);
    return result;
}

bool predict(const Dataset &dataset, const std::vector<int> &features, VoteResult &result) {
    std::vector<Neighbor> selected = selectNeighbors(dataset, features, nullptr);
    if (selected.empty()) {
        result.valid = false;
        return false;
    }
    result = vote(selected);
    return result.valid;
}

#include "app.hpp"

#include <algorithm>

long long rankingScore(const Route &route, int effective) {
    long long value = static_cast<long long>(effective) * 1000 + route.cost;
    return value;
}

bool rankingCompare(const Route &left, const Route &right) {
    long long leftScore = rankingScore(left, effectiveTime(left));
    long long rightScore = rankingScore(right, effectiveTime(right));
    if (leftScore != rightScore) {
        return leftScore < rightScore;
    }
    int leftMode = modeRank(left.mode);
    int rightMode = modeRank(right.mode);
    if (leftMode != rightMode) {
        return leftMode < rightMode;
    }
    return left.id < right.id;
}

std::string rankingOption(int position, const Route &route) {
    int effective = effectiveTime(route);
    long long value = rankingScore(route, effective);
    std::string text = "OPTION " + std::to_string(position) + " " + route.id;
    text += " " + route.mode + " " + std::to_string(effective);
    text += " " + std::to_string(route.cost) + " " + std::to_string(value);
    return text;
}

std::vector<Route> rankingTop(Store &store, const std::string &origin, const std::string &destination, int maxCost, int limit) {
    std::vector<Route> ordered = querySelect(store, origin, destination, maxCost);
    std::sort(ordered.begin(), ordered.end(), rankingCompare);
    std::vector<Route> result;
    std::size_t index = 0;
    while (index < ordered.size() && static_cast<int>(index) < limit) {
        result.push_back(ordered[index]);
        index += 1;
    }
    return result;
}

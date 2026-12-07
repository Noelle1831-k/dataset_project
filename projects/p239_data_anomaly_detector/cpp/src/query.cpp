#include "app.hpp"

bool comparePairs(const Record &left, const Record &right) {
    if (left.value != right.value) {
        return left.value < right.value;
    }
    return left.id < right.id;
}

std::vector<Record> sortedPairs(std::vector<Record> pairs) {
    std::sort(pairs.begin(), pairs.end(), comparePairs);
    return pairs;
}

bool inRange(const Record &pair, int low, int high) {
    return pair.value >= low && pair.value <= high;
}

bool boundsValid(int low, int high) {
    if (low > high) {
        return false;
    }
    if (low < kValueMin || high > kValueMax) {
        return false;
    }
    return true;
}

std::vector<Record> scan(const Dataset &dataset, int low, int high) {
    std::vector<Record> result;
    std::vector<Record> all = dsPairs(dataset);
    for (std::size_t index = 0; index < all.size(); index += 1) {
        if (inRange(all[index], low, high)) {
            result.push_back(all[index]);
        }
    }
    return sortedPairs(result);
}

std::vector<std::string> formatListing(const std::vector<Record> &pairs) {
    std::vector<std::string> lines;
    lines.push_back("COUNT " + std::to_string(pairs.size()));
    for (std::size_t index = 0; index < pairs.size(); index += 1) {
        lines.push_back(pairs[index].id + " " + std::to_string(pairs[index].value));
    }
    return lines;
}

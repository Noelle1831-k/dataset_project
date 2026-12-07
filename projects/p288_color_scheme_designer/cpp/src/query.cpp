#include "app.hpp"

bool matchesItem(const Item &item, int low, int high, int minSat) {
    if (item.hue < low || item.hue > high) {
        return false;
    }
    if (item.sat < minSat) {
        return false;
    }
    return true;
}

bool validateRange(long long low, long long high, long long minSat,
                   int &outLow, int &outHigh, int &outSat) {
    if (!inRange(low, 0, 359) || !inRange(high, 0, 359)) {
        return false;
    }
    if (low > high) {
        return false;
    }
    if (!inRange(minSat, 0, 1000)) {
        return false;
    }
    outLow = static_cast<int>(low);
    outHigh = static_cast<int>(high);
    outSat = static_cast<int>(minSat);
    return true;
}

std::vector<std::string> runQuery(Store &store, int low, int high, int minSat) {
    std::vector<std::string> out;
    std::vector<Item> ordered;
    std::vector<std::string> ids = sortedIds(store);
    for (size_t i = 0; i < ids.size(); ++i) {
        Item *item = getItem(store, ids[i]);
        if (item == NULL) {
            continue;
        }
        if (!matchesItem(*item, low, high, minSat)) {
            continue;
        }
        ordered.push_back(*item);
    }
    out.push_back("RESULT " + std::to_string(ordered.size()));
    for (size_t i = 0; i < ordered.size(); ++i) {
        const Item &item = ordered[i];
        out.push_back("ITEM " + item.id + " " + std::to_string(item.hue) + " " +
                      std::to_string(item.sat) + " " + std::to_string(item.bri) + " " +
                      std::to_string(scoreOf(item)) + " " + item.name);
    }
    return out;
}

#include "app.hpp"

static int medianOf(std::vector<int> values) {
    if (values.empty()) {
        return 0;
    }
    std::sort(values.begin(), values.end());
    int size = static_cast<int>(values.size());
    int mid = size / 2;
    if (size % 2 == 1) {
        return values[mid];
    }
    return (values[mid - 1] + values[mid]) / 2;
}

std::vector<std::string> collectStats(Store &store) {
    std::vector<Item> items;
    std::vector<int> hues;
    int totalSat = 0;
    int totalBri = 0;
    int totalScore = 0;
    std::vector<std::string> ids = sortedIds(store);
    for (size_t i = 0; i < ids.size(); ++i) {
        Item *item = getItem(store, ids[i]);
        if (item == NULL) {
            continue;
        }
        items.push_back(*item);
        hues.push_back(item->hue);
        totalSat += item->sat;
        totalBri += item->bri;
        totalScore += scoreOf(*item);
    }
    int count = static_cast<int>(items.size());
    int avgSat = count > 0 ? totalSat / count : 0;
    int avgBri = count > 0 ? totalBri / count : 0;
    int outliers = 0;
    for (int i = 0; i < count; ++i) {
        int spread = items[i].sat - avgSat;
        if (spread < 0) {
            spread = -spread;
        }
        if (spread > 250) {
            outliers += 1;
        }
    }
    int minHue = 0;
    int maxHue = 0;
    if (!hues.empty()) {
        minHue = hues[0];
        maxHue = hues[0];
        for (size_t i = 1; i < hues.size(); ++i) {
            if (hues[i] < minHue) {
                minHue = hues[i];
            }
            if (hues[i] > maxHue) {
                maxHue = hues[i];
            }
        }
    }
    std::vector<std::string> out;
    out.push_back("STAT COUNT " + std::to_string(count));
    out.push_back("STAT AVG_SAT " + std::to_string(avgSat));
    out.push_back("STAT AVG_BRI " + std::to_string(avgBri));
    out.push_back("STAT MEDIAN_HUE " + std::to_string(medianOf(hues)));
    out.push_back("STAT MIN_HUE " + std::to_string(minHue));
    out.push_back("STAT MAX_HUE " + std::to_string(maxHue));
    out.push_back("STAT TOTAL_SCORE " + std::to_string(totalScore));
    out.push_back("STAT OUTLIERS " + std::to_string(outliers));
    return out;
}

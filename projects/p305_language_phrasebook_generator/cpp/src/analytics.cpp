#include "app.hpp"

int lowerMedian(std::vector<int> values, int total) {
    if (total == 0) {
        return 0;
    }
    std::sort(values.begin(), values.end());
    int mid = total / 2;
    if (total % 2 == 1) {
        return values[static_cast<std::size_t>(mid)];
    }
    int left = values[static_cast<std::size_t>(mid - 1)];
    int right = values[static_cast<std::size_t>(mid)];
    return (left + right) / 2;
}

std::string progressBand(int mastery) {
    if (mastery >= MASTERED_AT) {
        return "mastered";
    }
    if (mastery >= 40) {
        return "familiar";
    }
    if (mastery > 0) {
        return "learning";
    }
    return "new";
}

Lines doStats(Store &store, const Lines &args) {
    Lines out;
    if (!args.empty()) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    std::vector<std::string> ids = sortedIds(store);
    int total = static_cast<int>(ids.size());
    std::vector<int> masteries;
    int masterySum = 0;
    int mastered = 0;
    int catCount[6] = {0, 0, 0, 0, 0, 0};
    int catSum[6] = {0, 0, 0, 0, 0, 0};
    for (int i = 0; i < total; i += 1) {
        const Record *rec = findRecord(store, ids[static_cast<std::size_t>(i)]);
        if (rec == NULL) {
            continue;
        }
        masteries.push_back(rec->mastery);
        masterySum += rec->mastery;
        if (rec->mastery >= MASTERED_AT) {
            mastered += 1;
        }
        int slot = categoryIndex(rec->cat);
        catCount[slot] += 1;
        catSum[slot] += rec->mastery;
    }
    int avg = 0;
    if (total != 0) {
        avg = masterySum / total;
    }
    int median = lowerMedian(masteries, total);
    out.push_back("TOTAL " + std::to_string(total));
    out.push_back("MASTERED " + std::to_string(mastered));
    out.push_back("AVG " + std::to_string(avg));
    out.push_back("MEDIAN " + std::to_string(median));
    int slot = 0;
    while (slot < 6) {
        int catAvg = 0;
        if (catCount[slot] != 0) {
            catAvg = catSum[slot] / catCount[slot];
        }
        out.push_back("CAT " + std::string(CATEGORIES[slot]) + " " +
                      std::to_string(catCount[slot]) + " " + std::to_string(catAvg));
        slot += 1;
    }
    return out;
}

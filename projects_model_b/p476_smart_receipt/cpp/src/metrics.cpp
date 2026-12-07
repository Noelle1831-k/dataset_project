#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> engine::metReport(const Registry &registry) {
    vector<i64> amounts;
    for (const Receipt *receipt : registry.values()) {
        amounts.push_back(receipt->amount);
    }
    sort(amounts.begin(), amounts.end());
    size_t count = amounts.size();
    i64 total = 0;
    for (i64 amount : amounts) {
        total += amount;
    }
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    if (count != 0) {
        mean = total / static_cast<i64>(count);
        if (count % 2 == 1) {
            median = amounts[count / 2];
        } else {
            median = (amounts[count / 2 - 1] + amounts[count / 2]) / 2;
        }
        i64 rank = static_cast<i64>((90 * count + 99) / 100);
        size_t index = static_cast<size_t>(max<i64>(0, rank - 1));
        p90 = amounts[index];
    }
    vector<string> lines;
    lines.push_back("SUMMARY count=" + to_string(count) + " total=" + domMoney(total) +
                    " mean=" + domMoney(mean) + " median=" + domMoney(median) +
                    " p90=" + domMoney(p90));

    vector<i64> categoryCount(CATEGORY_ORDER.size(), 0);
    vector<i64> categoryTotal(CATEGORY_ORDER.size(), 0);
    for (const Receipt *receipt : registry.values()) {
        size_t index = static_cast<size_t>(
            find(CATEGORY_ORDER.begin(), CATEGORY_ORDER.end(), receipt->category) -
            CATEGORY_ORDER.begin());
        categoryCount[index] += 1;
        categoryTotal[index] += receipt->amount;
    }
    for (size_t index = 0; index < CATEGORY_ORDER.size(); ++index) {
        if (categoryCount[index] == 0) {
            continue;
        }
        i64 bps = total == 0 ? 0 : categoryTotal[index] * 10000 / total;
        lines.push_back("CATEGORY " + CATEGORY_ORDER[index] + " count=" +
                        to_string(categoryCount[index]) + " total=" +
                        domMoney(categoryTotal[index]) + " bps=" + to_string(bps));
    }
    return lines;
}

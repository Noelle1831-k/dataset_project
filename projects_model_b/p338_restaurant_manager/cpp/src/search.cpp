#include "common.hpp"
using namespace std;
using namespace engine;
namespace engine {
i64 menuValue(const MenuItem &item, const string &key) {
    if (key == "profit") return item.revenue - item.foodCost;
    if (key == "revenue") return item.revenue;
    if (key == "sold") return item.sold;
    if (key == "quality") return item.quality;
    if (key == "price") return item.price;
    throw Error("BAD_ARG");
}

Ranking topMenu(const vector<MenuItem> &menu, const string &key, i64 limit) {
    if (limit < 1) throw Error("BAD_ARG");
    Ranking rows;
    for (const MenuItem &item : menu) rows.push_back({item.id, menuValue(item, key)});
    stable_sort(rows.begin(), rows.end(), [](const pair<string, i64> &left, const pair<string, i64> &right) {
        if (left.second != right.second) return left.second > right.second;
        return left.first < right.first;
    });
    if (static_cast<i64>(rows.size()) > limit) rows.resize(static_cast<size_t>(limit));
    return rows;
}

vector<string> filterMenu(const vector<MenuItem> &menu, i64 low, i64 high) {
    if (low > high) throw Error("RANGE");
    vector<string> ids;
    for (const MenuItem &item : menu) if (item.price >= low && item.price <= high) ids.push_back(item.id);
    sort(ids.begin(), ids.end());
    return ids;
}

vector<string> filterStaff(const vector<Staff> &staff, i64 low, i64 high) {
    if (low > high) throw Error("RANGE");
    vector<string> ids;
    for (const Staff &item : staff) if (item.skill >= low && item.skill <= high) ids.push_back(item.id);
    sort(ids.begin(), ids.end());
    return ids;
}
} // namespace engine

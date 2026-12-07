#include "common.hpp"

using namespace std;
using namespace engine;



vector<string> engine::reportLines(const Registry &registry) {
    vector<Item> rows = registry.list();
    Counters totals = registry.counters();
    i64 average = 0;
    i64 median = 0;
    string top = "-";
    if (!rows.empty()) {
        i64 prioritySum = 0;
        vector<i64> priorities;
        for (const Item &item : rows) {
            prioritySum += item.priority;
            priorities.push_back(item.priority);
        }
        average = prioritySum / static_cast<i64>(rows.size());
        sort(priorities.begin(), priorities.end());
        median = priorities[(priorities.size() - 1) / 2];
        vector<string> ids = topValueIds(rows, 3);
        top.clear();
        for (size_t index = 0; index < ids.size(); index += 1) {
            if (index > 0) {
                top += ",";
            }
            top += ids[index];
        }
    }
    return {"REPORT items=" + to_string(rows.size()) +
            " qty=" + to_string(totals.qty) + " spend=" + to_string(totals.spend) +
            " value=" + to_string(totals.value) + " avgp=" + to_string(average) +
            " medp=" + to_string(median) + " top=" + top};
}


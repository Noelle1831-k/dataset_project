#include "app.hpp"

#include <algorithm>
#include <map>

using namespace std;

vector<CatStat> buildCategories(const LedgerStore &store) {
    map<string, CatStat> table;
    for (const Tx &item : store.items) {
        auto found = table.find(item.category);
        if (found == table.end()) {
            CatStat fresh{item.category, 0, 0, 0, 0};
            table[item.category] = fresh;
        }
        CatStat &row = table[item.category];
        if (item.type == 'I') {
            row.income += item.amount;
        } else {
            row.expense += item.amount;
        }
        row.count += 1;
    }
    vector<CatStat> rows;
    for (auto &entry : table) {
        CatStat &row = entry.second;
        row.net = row.income - row.expense;
        rows.push_back(row);
    }
    return rows;
}

void sortCategories(vector<CatStat> &rows) {
    sort(rows.begin(), rows.end(), [](const CatStat &left, const CatStat &right) {
        if (left.net != right.net) {
            return left.net > right.net;
        }
        return left.category < right.category;
    });
}

vector<CatStat> topCategories(const LedgerStore &store, long long limit) {
    vector<CatStat> rows = buildCategories(store);
    sortCategories(rows);
    if (limit >= static_cast<long long>(rows.size())) {
        return rows;
    }
    size_t keep = static_cast<size_t>(limit);
    return vector<CatStat>(rows.begin(), rows.begin() + static_cast<long>(keep));
}

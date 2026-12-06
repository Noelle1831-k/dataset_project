#include "app.hpp"

#include <algorithm>

using namespace std;

bool matches(const Tx &item, char typeFilter, const string &category,
             int startDate, int endDate) {
    if (typeFilter != 'A' && item.type != typeFilter) {
        return false;
    }
    if (!category.empty() && item.category != category) {
        return false;
    }
    if (item.date < startDate || item.date > endDate) {
        return false;
    }
    return true;
}

vector<Tx> orderedSelection(const LedgerStore &store, char typeFilter,
                            const string &category, int startDate,
                            int endDate) {
    vector<Tx> selected;
    for (const Tx &item : store.items) {
        if (matches(item, typeFilter, category, startDate, endDate)) {
            selected.push_back(item);
        }
    }
    sort(selected.begin(), selected.end(), [](const Tx &left, const Tx &right) {
        if (left.date != right.date) {
            return left.date < right.date;
        }
        return left.id < right.id;
    });
    return selected;
}

int countSelection(const LedgerStore &store, char typeFilter,
                   const string &category, int startDate, int endDate) {
    int count = 0;
    for (const Tx &item : store.items) {
        if (matches(item, typeFilter, category, startDate, endDate)) {
            count += 1;
        }
    }
    return count;
}

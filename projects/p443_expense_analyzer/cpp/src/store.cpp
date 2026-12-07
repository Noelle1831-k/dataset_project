#include "app.hpp"

using namespace std;

bool getItem(const Store &st, int id, Item &out) {
    map<int, Item>::const_iterator it = st.items.find(id);
    if (it == st.items.end()) {
        return false;
    }
    out = it->second;
    return true;
}

void putItem(Store &st, const Item &it) {
    st.items[it.id] = it;
}

bool dropItem(Store &st, int id, Item &out) {
    map<int, Item>::iterator it = st.items.find(id);
    if (it == st.items.end()) {
        return false;
    }
    out = it->second;
    st.items.erase(it);
    return true;
}

long long setBudget(Store &st, const string &cat, long long cents) {
    long long prev = 0;
    map<string, long long>::iterator it = st.budgets.find(cat);
    if (it != st.budgets.end()) {
        prev = it->second;
    }
    st.budgets[cat] = cents;
    return prev;
}

long long getBudget(const Store &st, const string &cat) {
    map<string, long long>::const_iterator it = st.budgets.find(cat);
    if (it == st.budgets.end()) {
        return 0;
    }
    return it->second;
}

map<string, long long> categoryTotals(const Store &st) {
    map<string, long long> totals;
    for (map<int, Item>::const_iterator it = st.items.begin(); it != st.items.end(); ++it) {
        const Item &item = it->second;
        long long cur = 0;
        map<string, long long>::iterator f = totals.find(item.category);
        if (f != totals.end()) {
            cur = f->second;
        }
        totals[item.category] = cur + item.amount;
    }
    return totals;
}

vector<Item> sortedItems(const Store &st) {
    vector<Item> out;
    for (map<int, Item>::const_iterator it = st.items.begin(); it != st.items.end(); ++it) {
        out.push_back(it->second);
    }
    return out;
}

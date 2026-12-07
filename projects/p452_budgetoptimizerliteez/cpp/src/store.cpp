#include "app.hpp"

Entry *findEntry(Store &st, int eid) {
    std::map<int, int>::iterator found = st.index.find(eid);
    if (found == st.index.end()) {
        return nullptr;
    }
    int pos = found->second;
    if (pos < 0 || pos >= static_cast<int>(st.items.size())) {
        return nullptr;
    }
    return &st.items[static_cast<size_t>(pos)];
}

bool addEntry(Store &st, const Entry &entry) {
    if (static_cast<int>(st.items.size()) >= MAX_ITEMS) {
        return false;
    }
    st.index[entry.eid] = static_cast<int>(st.items.size());
    st.items.push_back(entry);
    return true;
}

bool removeEntry(Store &st, int eid, Entry *removed) {
    std::map<int, int>::iterator found = st.index.find(eid);
    if (found == st.index.end()) {
        return false;
    }
    int pos = found->second;
    if (removed != nullptr) {
        *removed = st.items[static_cast<size_t>(pos)];
    }
    st.items.erase(st.items.begin() + pos);
    st.index.erase(found);
    int cursor = pos;
    while (cursor < static_cast<int>(st.items.size())) {
        st.index[st.items[static_cast<size_t>(cursor)].eid] = cursor;
        cursor += 1;
    }
    return true;
}

bool hasGoal(const Store &st, const std::string &cat) {
    return st.goals.find(cat) != st.goals.end();
}

long long goalLimit(const Store &st, const std::string &cat) {
    std::map<std::string, long long>::const_iterator found = st.goals.find(cat);
    if (found == st.goals.end()) {
        return -1;
    }
    return found->second;
}

bool setGoal(Store &st, const std::string &cat, long long limit) {
    if (!hasGoal(st, cat) && static_cast<int>(st.goals.size()) >= MAX_GOALS) {
        return false;
    }
    st.goals[cat] = limit;
    return true;
}

void removeGoal(Store &st, const std::string &cat) {
    st.goals.erase(cat);
}

std::vector<long long> expenseAmounts(const Store &st) {
    std::vector<long long> amounts;
    for (size_t i = 0; i < st.items.size(); i += 1) {
        if (st.items[i].kind == 'E') {
            amounts.push_back(st.items[i].cents);
        }
    }
    return amounts;
}

std::map<std::string, long long> spendingByCategory(const Store &st) {
    std::map<std::string, long long> totals;
    for (size_t i = 0; i < st.items.size(); i += 1) {
        const Entry &entry = st.items[i];
        if (entry.kind != 'E') {
            continue;
        }
        long long current = 0;
        std::map<std::string, long long>::iterator found = totals.find(entry.cat);
        if (found != totals.end()) {
            current = found->second;
        }
        totals[entry.cat] = current + entry.cents;
    }
    return totals;
}

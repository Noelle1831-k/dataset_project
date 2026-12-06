#include "app.hpp"

bool Store::has(const std::string &eid) const {
    return items.find(eid) != items.end();
}

const Item &Store::get(const std::string &eid) const {
    return items.at(eid);
}

void Store::put(const std::string &eid, const std::string &cat, long long amount,
                long long date) {
    Item item;
    item.cat = cat;
    item.amount = amount;
    item.date = date;
    items[eid] = item;
}

void Store::remove(const std::string &eid) {
    items.erase(eid);
}

std::size_t Store::count() const {
    return items.size();
}

long long Store::total() const {
    long long accumulated = 0;
    for (std::map<std::string, Item>::const_iterator it = items.begin();
         it != items.end(); ++it) {
        accumulated += it->second.amount;
    }
    return accumulated;
}

std::vector<std::string> Store::categoryNames() const {
    std::vector<std::string> names;
    for (std::map<std::string, Item>::const_iterator it = items.begin();
         it != items.end(); ++it) {
        if (names.empty() || names.back() != it->second.cat) {
            bool found = false;
            for (std::size_t i = 0; i < names.size(); i += 1) {
                if (names[i] == it->second.cat) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                names.push_back(it->second.cat);
            }
        }
    }
    for (std::map<std::string, long long>::const_iterator it = budgets.begin();
         it != budgets.end(); ++it) {
        bool found = false;
        for (std::size_t i = 0; i < names.size(); i += 1) {
            if (names[i] == it->first) {
                found = true;
                break;
            }
        }
        if (!found) {
            names.push_back(it->first);
        }
    }
    for (std::size_t i = 0; i + 1 < names.size(); i += 1) {
        for (std::size_t j = 0; j + 1 < names.size() - i; j += 1) {
            if (names[j + 1] < names[j]) {
                std::string swap = names[j];
                names[j] = names[j + 1];
                names[j + 1] = swap;
            }
        }
    }
    return names;
}

void Store::setBudget(const std::string &cat, long long limit) {
    budgets[cat] = limit;
}

bool Store::hasBudget(const std::string &cat) const {
    return budgets.find(cat) != budgets.end();
}

long long Store::budgetOf(const std::string &cat) const {
    std::map<std::string, long long>::const_iterator it = budgets.find(cat);
    if (it == budgets.end()) {
        return 0;
    }
    return it->second;
}

void Store::dropBudget(const std::string &cat) {
    budgets.erase(cat);
}

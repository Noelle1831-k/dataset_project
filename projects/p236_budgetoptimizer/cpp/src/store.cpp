#include "app.hpp"

Entry *find_entry(State &state, const std::string &ident) {
    std::map<std::string, Entry>::iterator it = state.entries.find(ident);
    if (it == state.entries.end()) {
        return NULL;
    }
    return &it->second;
}

void add_entry(State &state, const Entry &entry) {
    state.entries[entry.id] = entry;
}

bool remove_entry(State &state, const std::string &ident, Entry &removed) {
    std::map<std::string, Entry>::iterator it = state.entries.find(ident);
    if (it == state.entries.end()) {
        return false;
    }
    removed = it->second;
    state.entries.erase(it);
    return true;
}

std::vector<Entry> collect_expenses(const State &state) {
    std::vector<Entry> pool;
    for (std::map<std::string, Entry>::const_iterator it = state.entries.begin();
         it != state.entries.end(); ++it) {
        if (it->second.kind == "OUT") {
            pool.push_back(it->second);
        }
    }
    return pool;
}

std::vector<Entry> collect_incomes(const State &state) {
    std::vector<Entry> pool;
    for (std::map<std::string, Entry>::const_iterator it = state.entries.begin();
         it != state.entries.end(); ++it) {
        if (it->second.kind == "IN") {
            pool.push_back(it->second);
        }
    }
    return pool;
}

long long expense_total(const State &state) {
    long long total = 0;
    std::vector<Entry> pool = collect_expenses(state);
    for (std::size_t i = 0; i < pool.size(); ++i) {
        total += pool[i].cents;
    }
    return total;
}

long long income_total(const State &state) {
    long long total = 0;
    std::vector<Entry> pool = collect_incomes(state);
    for (std::size_t i = 0; i < pool.size(); ++i) {
        total += pool[i].cents;
    }
    return total;
}

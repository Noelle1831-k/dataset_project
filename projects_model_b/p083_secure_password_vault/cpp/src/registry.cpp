#include "common.hpp"
using namespace std;
using namespace engine;

void Registry::add(const Entry& entry) { entries[entry.ident] = entry; }

Entry* Registry::get(const string& ident) {
    auto found = entries.find(ident);
    return found == entries.end() ? nullptr : &found->second;
}

bool Registry::contains(const string& ident) const { return entries.count(ident) > 0; }

void Registry::drop(const string& ident) { entries.erase(ident); }

void Registry::replace(const Entry& entry) { entries[entry.ident] = entry; }

void Registry::restore(const Entry& entry) { entries[entry.ident] = entry; }

i64 Registry::bump() { return ++revision; }

vector<Entry> Registry::allEntries() const {
    vector<Entry> result;
    for (const auto& pair : entries) result.push_back(pair.second);
    return result;
}

int Registry::vaultCount() const {
    std::set<std::string> vaults;
    for (const auto& pair : entries) vaults.insert(pair.second.vault);
    return static_cast<int>(vaults.size());
}

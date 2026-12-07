#include "common.hpp"

namespace engine {
using namespace std;

bool Registry::add(Verb verb) {
    if (records.count(verb.ident)) return false;
    counter += 1;
    verb.seq = counter;
    records.emplace(verb.ident, verb);
    return true;
}

Verb *Registry::get(const string &ident) {
    auto it = records.find(ident);
    return it == records.end() ? nullptr : &it->second;
}

bool Registry::remove(const string &ident) {
    auto it = records.find(ident);
    if (it == records.end()) return false;
    records.erase(it);
    return true;
}

vector<Verb> Registry::records_list() const {
    vector<Verb> out;
    out.reserve(records.size());
    for (const auto &item : records) out.push_back(item.second);
    sort(out.begin(), out.end(), [](const Verb &left, const Verb &right) {
        return left.ident < right.ident;
    });
    return out;
}

int Registry::count() const {
    return static_cast<int>(records.size());
}

RegistrySnapshot Registry::snapshot() const {
    RegistrySnapshot snap;
    snap.counter = counter;
    snap.records = records;
    return snap;
}

void Registry::restore(const RegistrySnapshot &snap) {
    counter = snap.counter;
    records = snap.records;
}
}

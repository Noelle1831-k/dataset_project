#include "common.hpp"

using namespace std;
using namespace engine;

bool Registry::has(const string &ident) const {
    return items.find(ident) != items.end();
}

void Registry::add(const Study &study) {
    items[study.ident] = study;
}

Study *Registry::get(const string &ident) {
    auto found = items.find(ident);
    if (found == items.end()) {
        return nullptr;
    }
    return &found->second;
}

bool Registry::remove(const string &ident) {
    auto found = items.find(ident);
    if (found == items.end()) {
        return false;
    }
    items.erase(found);
    return true;
}

size_t Registry::count() const {
    return items.size();
}

vector<Study> Registry::studies() const {
    vector<Study> rows;
    for (const auto &entry : items) {
        rows.push_back(entry.second);
    }
    sort(rows.begin(), rows.end(), [](const Study &left, const Study &right) {
        return left.ident < right.ident;
    });
    return rows;
}

map<string, i64> Registry::modality_counts() const {
    map<string, i64> counts;
    for (const string &name : MODALITIES) {
        counts[name] = 0;
    }
    for (const auto &entry : items) {
        counts[entry.second.modality] += 1;
    }
    return counts;
}

vector<Study> Registry::snapshot() const {
    return studies();
}

void Registry::restore(const vector<Study> &studies) {
    items.clear();
    for (const Study &study : studies) {
        items[study.ident] = study;
    }
}

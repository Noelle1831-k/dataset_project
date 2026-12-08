#include "common.hpp"
using namespace std;
using namespace engine;

bool Registry::contains(const string &driver) const {
    return runs.count(driver) > 0;
}

const Run *Registry::find(const string &driver) const {
    auto item = runs.find(driver);
    return item == runs.end() ? nullptr : &item->second;
}

void Registry::put(const Run &run) {
    runs[run.driver] = run;
}

bool Registry::drop(const string &driver) {
    return runs.erase(driver) > 0;
}

vector<Run> Registry::allRuns() const {
    vector<Run> result;
    for (const auto &item : runs) {
        result.push_back(item.second);
    }
    return result;
}

size_t Registry::count() const {
    return runs.size();
}

vector<Run> Registry::snapshot() const {
    return allRuns();
}

void Registry::restore(const vector<Run> &records) {
    runs.clear();
    for (const Run &record : records) {
        runs[record.driver] = record;
    }
}

#include "common.hpp"
using namespace std;
namespace engine {
bool Registry::Add(const Dataset& dataset) {
    if (records.count(dataset.name) > 0) {
        return false;
    }
    records[dataset.name] = dataset;
    return true;
}
bool Registry::Update(const Dataset& dataset) {
    if (records.count(dataset.name) == 0) {
        return false;
    }
    records[dataset.name] = dataset;
    return true;
}
bool Registry::Remove(const string& name) {
    return records.erase(name) > 0;
}
const Dataset* Registry::Find(const string& name) const {
    auto found = records.find(name);
    return found == records.end() ? nullptr : &found->second;
}
vector<string> Registry::Ids() const {
    vector<string> names;
    for (const auto& item : records) {
        names.push_back(item.first);
    }
    sort(names.begin(), names.end());
    return names;
}
int Registry::Count() const {
    return static_cast<int>(records.size());
}
map<string, vector<string>> Registry::Export() const {
    map<string, vector<string>> state;
    for (const auto& item : records) {
        state[item.first] = item.second.tokens;
    }
    return state;
}
void Registry::Restore(const map<string, vector<string>>& state) {
    records.clear();
    for (const auto& item : state) {
        Dataset dataset;
        BuildDataset(item.first, item.second, dataset);
        records[item.first] = dataset;
    }
}
}

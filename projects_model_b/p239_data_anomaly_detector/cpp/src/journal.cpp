#include "common.hpp"
using namespace std;
using namespace engine;

int Journal::record(const string &operation, const Registry &snapshot) {
    if (static_cast<int>(entries.size()) >= limit) entries.pop_front();
    entries.emplace_back(operation, snapshot);
    return static_cast<int>(entries.size());
}

bool Journal::rollback(string &operation, Registry &snapshot) {
    if (entries.empty()) return false;
    operation = entries.back().first;
    snapshot = entries.back().second;
    entries.pop_back();
    return true;
}

int Journal::depth() const { return static_cast<int>(entries.size()); }

vector<string> Journal::operations() const {
    vector<string> labels;
    for (const auto &entry : entries) labels.push_back(entry.first);
    return labels;
}

void Engine::snapshot(const string &operation) {
    journal.record(operation, registry.clone());
}

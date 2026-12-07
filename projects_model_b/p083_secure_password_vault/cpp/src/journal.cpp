#include "common.hpp"
using namespace std;
using namespace engine;

void Journal::noteRegister(const Entry& entry) { records.push_back({0, entry}); }

void Journal::noteUpdate(const Entry& before) { records.push_back({1, before}); }

void Journal::noteRemove(const Entry& before) { records.push_back({2, before}); }

int Journal::size() const { return static_cast<int>(records.size()); }

bool Journal::empty() const { return records.empty(); }

int Journal::rollback(Registry& registry, i64 steps) {
    int applied = 0;
    while (applied < steps && !records.empty()) {
        Record record = records.back();
        records.pop_back();
        if (record.kind == 0) registry.drop(record.saved.ident);
        else if (record.kind == 1) registry.replace(record.saved);
        else registry.restore(record.saved);
        ++applied;
    }
    return applied;
}

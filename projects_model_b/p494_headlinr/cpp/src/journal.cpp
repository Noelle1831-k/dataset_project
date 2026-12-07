#include "common.hpp"
using namespace std;
using namespace engine;

void Journal::capture(const Registry& registry, const map<string, i64>& prefs) {
    Snapshot snapshot;
    snapshot.registry = registry.snapshot();
    snapshot.preferences = prefs;
    entries.push_back(std::move(snapshot));
    if (entries.size() > 4096) entries.erase(entries.begin());
}

int Journal::rollback(int count, Registry& registry, map<string, i64>& prefs) {
    int applied = 0;
    while (applied < count && !entries.empty()) {
        Snapshot snapshot = std::move(entries.back());
        entries.pop_back();
        registry.restore(snapshot.registry);
        prefs = snapshot.preferences;
        applied += 1;
    }
    return applied;
}

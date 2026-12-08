#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::record(const string &kind, const string &id) {
    entries.push_back(Entry{kind, id});
}

bool Journal::empty() const {
    return entries.empty();
}

int Journal::rollback(Registry &registry, int steps) {
    int restored = 0;
    while (restored < steps && !entries.empty()) {
        const Entry entry = entries.back();
        entries.pop_back();
        if (entry.kind == "append") {
            Dataset *dataset = registry.get(entry.id);
            if (dataset != nullptr && !dataset->rows.empty()) dataset->rows.pop_back();
        } else {
            registry.remove(entry.id);
        }
        ++restored;
    }
    return restored;
}

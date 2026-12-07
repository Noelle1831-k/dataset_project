#include "common.hpp"

namespace engine {
using namespace std;

void Journal::record(const string &action, const RegistrySnapshot &snapshot) {
    serial += 1;
    entries.push_back({serial, action, snapshot});
}

int Journal::depth() const {
    return static_cast<int>(entries.size());
}

bool Journal::rollback(Registry &registry, string &line) {
    if (entries.empty()) {
        line = "ERR EMPTY";
        return false;
    }
    JournalEntry entry = entries.back();
    entries.pop_back();
    registry.restore(entry.snap);
    line = "OK ROLLBACK seq=" + to_string(entry.seq) + " action=" + entry.action;
    return true;
}
}

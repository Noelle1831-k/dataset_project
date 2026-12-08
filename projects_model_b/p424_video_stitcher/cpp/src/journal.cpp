#include "common.hpp"
using namespace std;
namespace engine {

void jrn_capture(Journal& journal, const Registry& registry) {
    if (journal.snapshots.size() == 256) {
        journal.snapshots.erase(journal.snapshots.begin());
        journal.labels.erase(journal.labels.begin());
    }
    journal.snapshots.push_back(registry);
    journal.labels.push_back("mutation");
}

bool jrn_rollback(Journal& journal, Registry& registry, int steps,
                  string& text, string& error) {
    if (steps < 1) {
        error = "ERR ARG";
        return false;
    }
    if (static_cast<size_t>(steps) > journal.snapshots.size()) {
        error = "ERR RANGE";
        return false;
    }
    size_t offset = journal.snapshots.size() - static_cast<size_t>(steps);
    Registry target = journal.snapshots[offset];
    journal.snapshots.erase(journal.snapshots.begin() + static_cast<long>(offset),
                            journal.snapshots.end());
    journal.labels.erase(journal.labels.begin() + static_cast<long>(offset), journal.labels.end());
    registry = target;
    text = "OK ROLLBACK steps=" + to_string(steps) +
        " remaining=" + to_string(journal.snapshots.size());
    return true;
}
}

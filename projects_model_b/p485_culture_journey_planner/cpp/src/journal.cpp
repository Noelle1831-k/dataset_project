#include "common.hpp"
using namespace std;
namespace engine {
void jrnSeed(Registry &registry, Journal &journal) {
    journal.history.clear();
    journal.history.push_back(regSnapshot(registry));
}
void jrnRecord(Registry &registry, Journal &journal) {
    journal.history.push_back(regSnapshot(registry));
}
size_t jrnDepth(const Journal &journal) {
    return journal.history.size() - 1;
}
bool jrnRollback(Registry &registry, Journal &journal, i64 steps, size_t &newSize) {
    if (steps < 0 || static_cast<size_t>(steps) > jrnDepth(journal)) {
        return false;
    }
    size_t keep = journal.history.size() - static_cast<size_t>(steps);
    regRestore(registry, journal.history[keep - 1]);
    journal.history.resize(keep);
    newSize = regSize(registry);
    return true;
}
}

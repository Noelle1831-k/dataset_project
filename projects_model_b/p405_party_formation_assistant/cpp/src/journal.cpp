#include "../src/common.hpp"
using namespace std;
using namespace engine;

namespace engine {

int jrn_depth(const Journal &journal) {
    return static_cast<int>(journal.entries.size());
}

bool jrn_record(Journal &journal, const Registry &reg) {
    journal.entries.push_back(reg_snapshot(reg));
    while (journal.entries.size() > static_cast<size_t>(kMaxJournal)) {
        journal.entries.pop_front();
    }
    return true;
}

int jrn_rollback(Journal &journal, Registry &reg, int steps) {
    int applied = 0;
    while (applied < steps && !journal.entries.empty()) {
        reg_restore(reg, journal.entries.back());
        journal.entries.pop_back();
        ++applied;
    }
    return applied;
}
}  // namespace engine

#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

void JournalLog::record(const Snapshot &snapshot) {
    entries_.push_back(snapshot);
}

size_t JournalLog::size() const {
    return entries_.size();
}

void JournalLog::apply_one(const Snapshot &snapshot, Registry &registry) {
    if (snapshot.action == "REGISTER") {
        Expense ignored;
        registry.remove(snapshot.ident, ignored);
        return;
    }
    if (snapshot.action == "UPDATE") {
        registry.update(snapshot.ident, snapshot.amount, snapshot.day);
        return;
    }
    if (snapshot.action == "REMOVE") {
        Expense restored{snapshot.ident, snapshot.category, snapshot.amount, snapshot.day};
        registry.restore(restored);
        return;
    }
    if (snapshot.action == "BUDGET") {
        if (snapshot.had_budget) {
            registry.set_budget(snapshot.category, snapshot.limit_cents);
        } else {
            registry.drop_budget(snapshot.category);
        }
    }
}

i64 JournalLog::rollback(i64 steps, Registry &registry) {
    i64 applied = 0;
    while (applied < steps && !entries_.empty()) {
        Snapshot snapshot = entries_.back();
        entries_.pop_back();
        apply_one(snapshot, registry);
        applied += 1;
    }
    return applied;
}

}  // namespace engine

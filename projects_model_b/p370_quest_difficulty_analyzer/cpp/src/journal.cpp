#include "common.hpp"

namespace engine {
using namespace std;

void JournalLog::record(const string &kind, const Quest *before, const Quest *after) {
    Transaction tx;
    tx.kind = kind;
    if (before != nullptr) {
        tx.hasBefore = true;
        tx.before = *before;
    }
    if (after != nullptr) {
        tx.hasAfter = true;
        tx.after = *after;
    }
    transactions_.push_back(tx);
}

i64 JournalLog::rollback(Registry &registry, i64 count) {
    if (transactions_.empty()) return 0;
    i64 steps = min<i64>(count, static_cast<i64>(transactions_.size()));
    for (i64 offset = 0; offset < steps; offset += 1) {
        const Transaction &tx = transactions_[transactions_.size() - 1 - static_cast<size_t>(offset)];
        if (tx.kind == "register") {
            if (tx.hasAfter && registry.find(tx.after.id) != nullptr) registry.remove(tx.after.id);
        } else if (tx.hasBefore) {
            registry.restore(tx.before);
        }
    }
    for (i64 offset = 0; offset < steps; offset += 1) transactions_.pop_back();
    return steps;
}

i64 JournalLog::size() const { return static_cast<i64>(transactions_.size()); }
void JournalLog::clear() { transactions_.clear(); }
} // namespace engine

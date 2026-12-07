#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

void Journal::record(i64 id, const Piece &before) {
    JournalEntry entry = snapshotOf(before);
    entry.id = id;
    entries_.push_back(entry);
    while (entries_.size() > 256) {
        entries_.pop_front();
    }
}

i64 Journal::size() const {
    return static_cast<i64>(entries_.size());
}

i64 Journal::undo(Registry &repo, i64 count) {
    i64 applied = 0;
    while (applied < count && !entries_.empty()) {
        const JournalEntry entry = entries_.back();
        entries_.pop_back();
        Piece *piece = repo.get(entry.id);
        if (piece == nullptr) {
            continue;
        }
        restorePiece(*piece, entry);
        applied += 1;
    }
    repo.recount();
    return applied;
}

void Journal::clear() {
    entries_.clear();
}

} // namespace engine

#include "common.hpp"

namespace engine {
using namespace std;

void Journal::clear() {
    entries_.clear();
}

void Journal::record(const string& kind, int score, const Board& board,
                     const Registry& registry) {
    JournalEntry entry;
    entry.kind = kind;
    entry.score = score;
    entry.board = board.clone();
    entry.registry = registry.snapshot();
    entries_.push_back(entry);
}

int Journal::size() const {
    return static_cast<int>(entries_.size());
}

int Journal::total_points() const {
    int total = 0;
    for (const JournalEntry& entry : entries_) {
        total += entry.score;
    }
    return total;
}

vector<int> Journal::point_values() const {
    vector<int> values;
    for (const JournalEntry& entry : entries_) {
        values.push_back(entry.score);
    }
    return values;
}

bool Journal::rewind(int count, JournalEntry& oldest, int& actual) {
    if (entries_.empty()) {
        actual = 0;
        return false;
    }
    actual = min(count, size());
    oldest = entries_[entries_.size() - actual];
    for (int i = 0; i < actual; ++i) {
        entries_.pop_back();
    }
    return true;
}
}

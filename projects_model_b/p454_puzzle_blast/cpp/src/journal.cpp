#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine {

JournalLog::JournalLog(size_t limit) : limit_(limit) {}

void JournalLog::push(const GameState &snapshot) {
    entries_.push_back(snapshot);
    if (entries_.size() > limit_) entries_.pop_front();
}

bool JournalLog::pop(GameState &restored) {
    if (entries_.empty()) return false;
    restored = entries_.back();
    entries_.pop_back();
    return true;
}

size_t JournalLog::depth() const {
    return entries_.size();
}

void JournalLog::clear() {
    entries_.clear();
}

}  // namespace engine

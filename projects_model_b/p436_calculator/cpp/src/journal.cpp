#include "common.hpp"

using namespace std;

namespace engine {

Journal::Journal(std::size_t capacity) : capacity_(capacity) {}

int Journal::push(i64 rid, bool existed, const Record &image) {
    JournalEntry entry;
    entry.rid = rid;
    entry.existed = existed;
    entry.image = image;
    entries_.push_back(entry);
    while (entries_.size() > capacity_) {
        entries_.pop_front();
    }
    return static_cast<int>(entries_.size());
}

std::size_t Journal::depth() const {
    return entries_.size();
}

std::vector<JournalEntry> Journal::pop(std::size_t count) {
    std::vector<JournalEntry> taken;
    while (count > 0 && !entries_.empty()) {
        taken.push_back(entries_.back());
        entries_.pop_back();
        count -= 1;
    }
    return taken;
}

void Journal::clear() {
    entries_.clear();
}

}  // namespace engine

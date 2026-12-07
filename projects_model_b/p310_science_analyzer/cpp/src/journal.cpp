#include "common.hpp"

namespace engine {

using namespace std;

size_t JournalLog::length() const {
    return entries_.size();
}

void JournalLog::record_register(const Sample &sample) {
    entries_.push_back(Entry{Kind::Register, sample, Sample{}});
}

void JournalLog::record_update(const Sample &previous, const Sample &current) {
    entries_.push_back(Entry{Kind::Update, current, previous});
}

void JournalLog::record_remove(const Sample &sample) {
    entries_.push_back(Entry{Kind::Remove, sample, Sample{}});
}

const JournalLog::Entry *JournalLog::peek() const {
    if (entries_.empty()) return nullptr;
    return &entries_.back();
}

size_t JournalLog::replay_undo(size_t count, Registry &registry) {
    size_t undone = 0;
    while (undone < count && !entries_.empty()) {
        Entry entry = entries_.back();
        entries_.pop_back();
        if (entry.kind == Kind::Register) {
            registry.remove(entry.current.id);
        } else if (entry.kind == Kind::Update) {
            registry.replace(entry.previous);
        } else {
            registry.add(entry.current);
        }
        undone += 1;
    }
    return undone;
}

}  // namespace engine

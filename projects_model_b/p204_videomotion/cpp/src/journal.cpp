#include "common.hpp"

using namespace std;

namespace engine {

void Journal::push(const JournalEntry& entry) {
    if (entries_.size() >= kMaxJournalDepth) {
        entries_.pop_front();
    }
    entries_.push_back(entry);
}

void Journal::recordAdd(const std::string& clipId) {
    JournalEntry entry;
    entry.kind = "ADD";
    entry.clip = clipId;
    entry.frame = -1;
    push(entry);
}

void Journal::recordMark(const std::string& clipId, i64 frame, const MarkResult& previous) {
    JournalEntry entry;
    entry.kind = "MARK";
    entry.clip = clipId;
    entry.frame = frame;
    entry.hadPrev = previous.hadPrev;
    entry.prev = previous.prev;
    push(entry);
}

std::size_t Journal::depth() const {
    return entries_.size();
}

bool Journal::empty() const {
    return entries_.empty();
}

const JournalEntry* Journal::peek() const {
    return entries_.empty() ? nullptr : &entries_.back();
}

bool Journal::replayLast(Registry& registry) {
    if (entries_.empty()) {
        return false;
    }
    JournalEntry entry = entries_.back();
    entries_.pop_back();
    Clip* clip = registry.find(entry.clip);
    if (entry.kind == "ADD") {
        registry.remove(entry.clip);
    } else if (clip != nullptr) {
        if (entry.hadPrev) {
            clip->applyMark(entry.frame, entry.prev);
        } else {
            clip->clearMark(entry.frame);
        }
    }
    registry.note("rollbacks");
    return true;
}

}  // namespace engine

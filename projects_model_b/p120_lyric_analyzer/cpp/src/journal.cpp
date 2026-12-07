#include "common.hpp"
namespace engine {
using namespace std;

void Journal::record(const Song* before, const string& sid) {
    Entry entry;
    entry.sid = sid;
    if (before != nullptr) {
        entry.has_before = true;
        entry.snapshot = cloneSong(*before);
    }
    entries.push_back(entry);
    if (entries.size() > limit) entries.pop_front();
}

size_t Journal::size() const {
    return entries.size();
}

pair<i64, i64> Journal::rollback(Registry& registry, i64 steps) {
    if (steps > static_cast<i64>(entries.size())) throw Error(Status::Empty);
    i64 restored = 0;
    while (restored < steps) {
        Entry entry = entries.back();
        entries.pop_back();
        if (entry.has_before) {
            registry.put(cloneSong(entry.snapshot));
        } else {
            registry.remove(entry.sid);
        }
        restored += 1;
    }
    return {restored, static_cast<i64>(entries.size())};
}

} // namespace engine

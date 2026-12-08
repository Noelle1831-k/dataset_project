#include "common.hpp"

using namespace std;

namespace engine {

void journal_record(Journal &log, const string &vid, const Vehicle *before) {
    JournalEntry entry;
    entry.vid = vid;
    if (before != nullptr) {
        entry.had_before = true;
        entry.before = *before;
    }
    log.entries.push_back(entry);
}

i64 journal_remaining(const Journal &log) {
    return static_cast<i64>(log.entries.size());
}

i64 journal_replay(Journal &log, Registry &reg, i64 limit) {
    i64 restored = 0;
    while (restored < limit && !log.entries.empty()) {
        const JournalEntry entry = log.entries.back();
        log.entries.pop_back();
        if (entry.had_before) {
            registry_replace(reg, entry.before);
        } else {
            registry_drop(reg, entry.vid);
        }
        restored += 1;
    }
    return restored;
}

}  // namespace engine

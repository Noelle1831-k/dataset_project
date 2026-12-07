#include "common.hpp"

namespace engine {

void JournalLog::record(const Document &doc, const std::string &action) {
    entries_[doc.id].push_back(Snapshot{doc.text, doc.revision, doc.status, action});
}

i64 JournalLog::history(const std::string &id) const {
    auto item = entries_.find(id);
    return item == entries_.end() ? 0 : static_cast<i64>(item->second.size());
}

i64 JournalLog::undo(Document &doc, i64 steps) {
    auto item = entries_.find(doc.id);
    if (item == entries_.end() || static_cast<i64>(item->second.size()) < steps) {
        return 0;
    }
    for (i64 index = 0; index < steps; ++index) {
        Snapshot snapshot = item->second.back();
        item->second.pop_back();
        doc.text = snapshot.text;
        doc.revision = snapshot.revision;
        doc.status = snapshot.status;
    }
    return steps;
}

void JournalLog::discard(const std::string &id) {
    entries_.erase(id);
}

}  // namespace engine

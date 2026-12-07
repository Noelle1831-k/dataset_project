#include "common.hpp"
using namespace std;
using namespace engine;

int Journal::size() const {
    return static_cast<int>(entries.size());
}

bool Journal::record(const string& kind, const Book* book, const string& id) {
    JournalEntry entry;
    entry.kind = kind;
    entry.id = id;
    if (book != nullptr) {
        entry.has_book = true;
        entry.previous = copy_book(*book);
    }
    entries.push_back(entry);
    if (static_cast<int>(entries.size()) > MAX_JOURNAL) entries.pop_front();
    return true;
}

int Journal::rollback(Registry& registry, int count) {
    int restored = 0;
    while (restored < count && !entries.empty()) {
        JournalEntry entry = entries.back();
        entries.pop_back();
        if (entry.kind == "REGISTER") {
            registry.remove(entry.id);
        } else if (entry.has_book) {
            registry.restore(entry.previous);
        }
        ++restored;
    }
    return restored;
}

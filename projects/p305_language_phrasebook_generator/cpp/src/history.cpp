#include "app.hpp"

void journalPush(Journal &journal, const std::string &id, const std::string &op,
                 const Image &image) {
    Entry entry;
    entry.id = id;
    entry.op = op;
    entry.image = image;
    journal.entries.push_back(entry);
    std::size_t limit = journal.limit;
    if (journal.entries.size() > limit) {
        std::size_t excess = journal.entries.size() - limit;
        journal.entries.erase(journal.entries.begin(), journal.entries.begin() + excess);
    }
}

Lines undoCommand(Store &store, Journal &journal) {
    Lines out;
    if (journal.entries.empty()) {
        out.push_back("ERR EMPTY");
        return out;
    }
    Entry entry = journal.entries.back();
    journal.entries.pop_back();
    restoreImage(store, entry.id, entry.image);
    out.push_back("OK UNDO " + entry.op);
    return out;
}

int journalDepth(const Journal &journal) {
    int total = 0;
    std::size_t index = 0;
    while (index < journal.entries.size()) {
        total += 1;
        index += 1;
    }
    return total;
}

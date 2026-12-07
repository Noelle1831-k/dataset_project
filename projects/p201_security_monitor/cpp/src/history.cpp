#include "app.hpp"

#include <string>
#include <vector>

namespace mon {

static void journalPush(Journal &journal, const JournalEntry &entry) {
    journal.stack.push_back(entry);
    if (static_cast<int>(journal.stack.size()) > HISTORY_LIMIT) {
        journal.stack.erase(journal.stack.begin());
    }
}

void journalAdd(Journal &journal, const Flow &flow) {
    JournalEntry entry;
    entry.op = "ADD";
    entry.id = flow.id;
    entry.bytes = flow.bytes;
    entry.flags = flow.flags;
    entry.snapshot = flow;
    journalPush(journal, entry);
}

void journalUpdate(Journal &journal, int id, long long bytes, int flags) {
    JournalEntry entry;
    entry.op = "UPD";
    entry.id = id;
    entry.bytes = bytes;
    entry.flags = flags;
    entry.snapshot = makeFlow(id, "", "", 0, bytes, flags);
    journalPush(journal, entry);
}

void journalDelete(Journal &journal, const Flow &flow) {
    JournalEntry entry;
    entry.op = "DEL";
    entry.id = flow.id;
    entry.bytes = flow.bytes;
    entry.flags = flow.flags;
    entry.snapshot = flow;
    journalPush(journal, entry);
}

UndoResult journalUndo(Journal &journal, Store &store) {
    UndoResult result;
    result.error = "";
    result.op = "";
    result.id = 0;
    result.score = 0;
    if (journal.stack.empty()) {
        result.error = "ERR UNDO";
        return result;
    }
    JournalEntry entry = journal.stack.back();
    journal.stack.pop_back();
    result.op = entry.op;
    result.id = entry.id;
    if (entry.op == "ADD") {
        storeRemove(store, entry.id);
        return result;
    }
    if (entry.op == "UPD") {
        Flow *flow = storeGet(store, entry.id);
        if (flow == nullptr) {
            result.error = "ERR NOENT";
            return result;
        }
        flow->bytes = entry.bytes;
        flow->flags = entry.flags;
        result.score = riskScore(*flow);
        return result;
    }
    Flow *existing = storeGet(store, entry.id);
    if (existing == nullptr) {
        storeInsert(store, entry.snapshot);
        result.score = riskScore(entry.snapshot);
    } else {
        result.score = riskScore(*existing);
    }
    return result;
}

}  // namespace mon

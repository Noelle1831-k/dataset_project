#include "app.hpp"

bool pushHistory(Store &st, const HistRecord &record) {
    if (static_cast<int>(st.hist.size()) >= MAX_HISTORY) {
        return false;
    }
    st.hist.push_back(record);
    return true;
}

std::vector<std::string> handleUndo(Store &st) {
    if (st.hist.empty()) {
        return {"ERR NOTHING"};
    }
    HistRecord record = st.hist.back();
    st.hist.pop_back();
    if (record.tag == "del") {
        Entry discarded;
        removeEntry(st, record.eid, &discarded);
    } else if (record.tag == "upd") {
        Entry *entry = findEntry(st, record.eid);
        if (entry != nullptr) {
            entry->cents = record.oldCents;
            entry->day = record.oldDay;
        }
    } else if (record.tag == "add") {
        addEntry(st, record.snapshot);
    } else {
        if (!record.hadGoal) {
            removeGoal(st, record.cat);
        } else {
            setGoal(st, record.cat, record.oldLimit);
        }
    }
    return {"OK UNDO " + std::to_string(st.hist.size())};
}

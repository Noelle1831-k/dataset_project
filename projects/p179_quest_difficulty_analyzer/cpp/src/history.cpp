#include "app.hpp"

void historyRecord(UndoStack &undo, const std::string &action, const Quest &quest) {
    if (static_cast<int>(undo.entries.size()) >= MAX_HISTORY) {
        undo.entries.erase(undo.entries.begin());
    }
    HistoryEntry entry;
    entry.action = action;
    entry.quest = quest;
    undo.entries.push_back(entry);
}

bool historyRevert(UndoStack &undo, Roster &roster, std::string &action, std::string &qid) {
    if (undo.entries.empty()) {
        return false;
    }
    HistoryEntry entry = undo.entries.back();
    undo.entries.pop_back();
    action = entry.action;
    qid = entry.quest.qid;
    if (entry.action == "ADD") {
        rosterErase(roster, entry.quest.qid);
    } else {
        rosterInsert(roster, entry.quest);
    }
    return true;
}

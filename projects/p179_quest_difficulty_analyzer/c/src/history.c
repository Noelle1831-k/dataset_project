#include "app.h"

void history_record(UndoStack *undo, const char *action, const Quest *quest) {
    if (undo->count >= MAX_HISTORY) {
        memmove(&undo->entries[0], &undo->entries[1],
                (size_t)(MAX_HISTORY - 1) * sizeof(HistoryEntry));
        undo->count = MAX_HISTORY - 1;
    }
    HistoryEntry *entry = &undo->entries[undo->count];
    strcpy(entry->action, action);
    entry->quest = *quest;
    undo->count += 1;
}

int history_revert(UndoStack *undo, Roster *roster, char action[16], char qid[32]) {
    if (undo->count == 0) {
        return 0;
    }
    undo->count -= 1;
    HistoryEntry entry = undo->entries[undo->count];
    strcpy(action, entry.action);
    strcpy(qid, entry.quest.qid);
    if (strcmp(entry.action, "ADD") == 0) {
        roster_erase(roster, entry.quest.qid);
    } else {
        roster_insert(roster, &entry.quest);
    }
    return 1;
}

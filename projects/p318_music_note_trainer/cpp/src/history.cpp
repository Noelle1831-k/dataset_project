#include "app.hpp"

#include <string>

using namespace std;

static HistoryEntry makeEntry(int kind, const Exercise &item) {
    HistoryEntry entry;
    entry.kind = kind;
    entry.id = item.id;
    entry.note = item.note;
    entry.interval = item.interval;
    entry.difficulty = item.difficulty;
    entry.attempts = item.attempts;
    entry.correct = item.correct;
    return entry;
}

void historyRecordAdd(vector<HistoryEntry> &history, int id) {
    HistoryEntry entry = {1, id, 0, 0, 0, 0, 0};
    history.push_back(entry);
}

void historyRecordAnswer(vector<HistoryEntry> &history, const Exercise &item) {
    history.push_back(makeEntry(2, item));
}

void historyRecordUpdate(vector<HistoryEntry> &history, const Exercise &item) {
    history.push_back(makeEntry(3, item));
}

void historyRecordDelete(vector<HistoryEntry> &history, const Exercise &item) {
    history.push_back(makeEntry(4, item));
}

bool historyUndo(Store &store, vector<HistoryEntry> &history) {
    if (history.empty()) {
        return false;
    }
    HistoryEntry entry = history.back();
    history.pop_back();
    if (entry.kind == 1) {
        storeRemove(store, entry.id);
    } else if (entry.kind == 2) {
        Exercise *item = storeGet(store, entry.id);
        if (item != nullptr) {
            item->attempts = entry.attempts;
            item->correct = entry.correct;
        }
    } else if (entry.kind == 3) {
        Exercise *item = storeGet(store, entry.id);
        if (item != nullptr) {
            item->note = entry.note;
            item->interval = entry.interval;
            item->difficulty = entry.difficulty;
            item->attempts = entry.attempts;
            item->correct = entry.correct;
        }
    } else {
        Exercise restored = {entry.id, entry.note, entry.interval,
                             entry.difficulty, entry.attempts, entry.correct};
        storeAdd(store, restored);
    }
    return true;
}

#include "app.hpp"

#include <string>

using namespace std;

string addExercise(Store &store, vector<HistoryEntry> &history,
                   int id, int note, int interval, int difficulty) {
    Exercise item = {id, note, interval, difficulty, 0, 0};
    if (!storeAdd(store, item)) {
        return "ERR DUP_ID";
    }
    historyRecordAdd(history, id);
    return "OK ADD " + to_string(id);
}

string answerExercise(Store &store, vector<HistoryEntry> &history, int id, int pitch) {
    Exercise *item = storeGet(store, id);
    if (item == nullptr) {
        return "ERR MISSING";
    }
    historyRecordAnswer(history, *item);
    item->attempts += 1;
    bool correct = isCorrectAnswer(*item, pitch);
    if (correct) {
        item->correct += 1;
    }
    string status = correct ? "CORRECT" : "WRONG";
    return "OK ANSWER " + to_string(id) + " " + status + " "
        + to_string(item->attempts) + " " + to_string(item->correct);
}

string updateExercise(Store &store, vector<HistoryEntry> &history,
                      int id, int note, int interval, int difficulty) {
    Exercise *item = storeGet(store, id);
    if (item == nullptr) {
        return "ERR MISSING";
    }
    historyRecordUpdate(history, *item);
    item->note = note;
    item->interval = interval;
    item->difficulty = difficulty;
    return "OK UPDATE " + to_string(id);
}

string deleteExercise(Store &store, vector<HistoryEntry> &history, int id) {
    Exercise *item = storeGet(store, id);
    if (item == nullptr) {
        return "ERR MISSING";
    }
    historyRecordDelete(history, *item);
    storeRemove(store, id);
    return "OK DELETE " + to_string(id);
}

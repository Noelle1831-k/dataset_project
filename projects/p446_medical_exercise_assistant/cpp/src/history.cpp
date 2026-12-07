#include "app.hpp"

using namespace std;

static const int MAX_HISTORY = 256;

void history_capture(Store& store, const string& action) {
    if (static_cast<int>(store.history.size()) >= MAX_HISTORY) {
        store.history.erase(store.history.begin());
    }
    Snapshot frame;
    frame.action = action;
    frame.exercises = store.exercises;
    frame.prescriptions = store.prescriptions;
    store.history.push_back(frame);
}

string history_undo(Store& store) {
    if (store.history.empty()) {
        return "";
    }
    Snapshot frame = store.history.back();
    store.history.pop_back();
    store.exercises = frame.exercises;
    store.prescriptions = frame.prescriptions;
    return frame.action;
}

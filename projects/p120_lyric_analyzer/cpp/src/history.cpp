#include "app.hpp"

using namespace std;

void History::record(const string &kind, const string &song_id,
                     int index, const string &old_text) {
    Action action;
    action.kind = kind;
    action.song_id = song_id;
    action.index = index;
    action.old_text = old_text;
    actions.push_back(action);
}

bool History::empty() const {
    return actions.empty();
}

string History::undo(Store &store) {
    if (actions.empty()) {
        return "ERR EMPTY_HISTORY";
    }
    Action action = actions.back();
    actions.pop_back();
    Song *song = store.find(action.song_id);
    if (action.kind == "CREATE") {
        store.drop(action.song_id);
    } else if (action.kind == "ADD") {
        if (song == nullptr) {
            return "ERR NO_SONG";
        }
        store.pop_last(*song);
    } else if (action.kind == "SET") {
        if (song == nullptr) {
            return "ERR NO_SONG";
        }
        store.set_line(*song, action.index, action.old_text);
    } else if (action.kind == "DEL") {
        if (song == nullptr) {
            return "ERR NO_SONG";
        }
        store.insert_line(*song, action.index, action.old_text);
    } else {
        return "ERR CMD";
    }
    return "OK UNDO " + action.kind + " " + action.song_id;
}

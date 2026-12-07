#include "app.hpp"

void push_record(AppState &state, const Record &record) {
    state.history.push_back(record);
    while (state.history.size() > 64) {
        state.history.erase(state.history.begin());
    }
}

bool undo_video(AppState &state, const string &vid, string &op, int &affected) {
    int pos = (int)state.history.size() - 1;
    while (pos >= 0) {
        if (state.history[pos].vid == vid) {
            Record record = state.history[pos];
            state.history.erase(state.history.begin() + pos);
            Video *video = lookup(state, vid);
            if (video == NULL) {
                return false;
            }
            for (size_t i = 0; i < record.after.size(); i += 1) {
                remove_cue(*video, record.after[i].index);
            }
            for (size_t i = 0; i < record.before.size(); i += 1) {
                restore(*video, record.before[i]);
            }
            op = record.op;
            if (!record.before.empty()) {
                affected = (int)record.before.size();
            } else {
                affected = (int)record.after.size();
            }
            return true;
        }
        pos -= 1;
    }
    return false;
}

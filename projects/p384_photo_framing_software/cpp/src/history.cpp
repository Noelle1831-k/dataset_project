#include "app.hpp"

using namespace std;

string cmd_undo(Store &st) {
    if (st.history.empty()) {
        return "ERR NO_UNDO";
    }
    HistoryEntry entry = st.history.back();
    st.history.pop_back();
    int fid = entry.id;
    if (entry.kind == "frame") {
        int idx = st.index_of(fid);
        if (idx >= 0) {
            st.remove_at(idx);
        }
    } else if (entry.kind == "delete") {
        int at = entry.index;
        if (at > (int)st.frames.size()) {
            at = (int)st.frames.size();
        }
        if (at < 0) {
            at = 0;
        }
        st.frames.insert(st.frames.begin() + at, entry.removed);
    } else {
        Frame *frame = st.find(fid);
        if (frame != NULL && entry.before.valid) {
            frame_restore(*frame, entry.before);
        }
    }
    return "OK UNDO " + entry.kind + " " + to_string(fid);
}

#include "app.hpp"

void record_place(Store &st, int pid, int r, int c, char tile, int gain) {
    Action entry;
    entry.kind = 'P';
    entry.pid = pid;
    entry.r = r;
    entry.c = c;
    entry.tile = tile;
    entry.delta = gain;
    st.history.push_back(entry);
}

void record_remove(Store &st, int pid, int r, int c, char tile, int delta) {
    Action entry;
    entry.kind = 'R';
    entry.pid = pid;
    entry.r = r;
    entry.c = c;
    entry.tile = tile;
    entry.delta = delta;
    st.history.push_back(entry);
}

int history_depth(const Store &st) {
    return static_cast<int>(st.history.size());
}

string undo_last(Store &st) {
    if (st.history.empty()) {
        return "ERR NO_UNDO";
    }
    Action entry = st.history.back();
    st.history.pop_back();
    if (entry.kind == 'P') {
        st.clear_cell(entry.r, entry.c);
        st.counts[entry.pid] -= 1;
        st.bump(entry.pid, -entry.delta);
        st.played -= 1;
    } else {
        st.set_cell(entry.r, entry.c, entry.tile, entry.pid);
        st.counts[entry.pid] += 1;
        st.bump(entry.pid, -entry.delta);
    }
    st.undone += 1;
    return "OK " + to_string(st.undone);
}

string cmd_undo(Store &st, const vector<string> &args) {
    if (!args.empty()) {
        return "ERR BAD_ARGS";
    }
    if (st.n_players == 0) {
        return "ERR NO_INIT";
    }
    return undo_last(st);
}

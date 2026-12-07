#include "app.hpp"

void pushSnapshot(State &st, const string &label, const string &detail) {
    Snapshot snap = cloneState(st);
    snap.label = label;
    snap.detail = detail;
    st.history.push_back(snap);
    while (static_cast<int>(st.history.size()) > MAX_HISTORY) {
        st.history.erase(st.history.begin());
    }
}

void recordAction(State &st, const string &label, const string &detail) {
    st.actionSeq += 1;
    Action item;
    item.seq = st.actionSeq;
    item.label = label;
    item.detail = detail;
    st.actions.push_back(item);
}

string runUndo(State &st, const vector<string> &toks) {
    if (!st.ready) {
        return fail("E_STATE");
    }
    if (toks.size() != 1) {
        return fail("E_ARGS");
    }
    if (st.history.empty()) {
        return fail("E_EMPTY");
    }
    Snapshot snap = st.history.back();
    st.history.pop_back();
    restoreState(st, snap);
    st.undos += 1;
    recordAction(st, "UNDO", snap.label);
    return "OK UNDO action=" + snap.label + " rolls=" + to_string(st.rolls.size());
}

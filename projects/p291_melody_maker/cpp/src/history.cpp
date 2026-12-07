#include "app.hpp"

void history_record(History &hist, const Op &op)
{
    if (static_cast<int>(hist.ops.size()) >= MAX_HIST) {
        hist.ops.erase(hist.ops.begin());
    }
    hist.ops.push_back(op);
}

int history_depth(const History &hist)
{
    return static_cast<int>(hist.ops.size());
}

std::string apply_inverse(Store &st, const Op &op)
{
    if (op.kind == 1 || op.kind == 2) {
        int idx = store_find(st, op.sid);
        if (idx >= 0) {
            store_remove(st, idx);
        }
        return std::string("OK UNDO ") + (op.kind == 1 ? "ADD " : "COPY ") + op.sid;
    }
    if (op.kind == 3) {
        Note *ev = store_get(st, op.sid);
        if (ev != NULL) {
            if (op.field == "pitch") {
                ev->pitch = op.old_v;
            } else if (op.field == "dur") {
                ev->dur = op.old_v;
            } else if (op.field == "vel") {
                ev->vel = op.old_v;
            }
        }
        return "OK UNDO SET " + op.sid;
    }
    if (op.kind == 4) {
        if (op.has_note) {
            store_insert(st, op.pos, op.note);
        }
        return "OK UNDO DEL " + op.sid;
    }
    if (op.kind == 5) {
        if (op.style_idx >= 0 && op.style_idx < STYLE_COUNT) {
            st.style_idx = op.style_idx;
        }
        return std::string("OK UNDO STYLE ") + style_name(st);
    }
    return "ERR NO_UNDO";
}

std::string history_undo(Store &st, History &hist)
{
    if (hist.ops.empty()) {
        return "ERR NO_UNDO";
    }
    Op op = hist.ops.back();
    hist.ops.pop_back();
    return apply_inverse(st, op);
}

#include "app.hpp"
using namespace std;

static const size_t MAX_FRAMES = 256;

void record_frame(History &h, int op, const Item &item) {
    Frame frame;
    frame.op = op;
    frame.snapshot = item;
    h.frames.push_back(frame);
    if (h.frames.size() > MAX_FRAMES) {
        size_t overflow = h.frames.size() - MAX_FRAMES;
        h.frames.erase(h.frames.begin(), h.frames.begin() + (long) overflow);
    }
}

bool undo_last(Globals &g, History &h, Frame &out) {
    if (h.frames.empty()) {
        return false;
    }
    out = h.frames.back();
    h.frames.pop_back();
    if (out.op == OP_ADD) {
        remove_item(g, out.snapshot.ident);
    } else {
        insert_item(g, out.snapshot);
    }
    return true;
}

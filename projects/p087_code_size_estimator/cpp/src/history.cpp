#include "app.hpp"

using namespace std;

namespace cse {

void History::record(const string &label, const Snapshot &before, const Snapshot &after) {
    frames.resize(pos);
    Frame frame;
    frame.label = label;
    frame.before = before;
    frame.after = after;
    frames.push_back(frame);
    pos = static_cast<int>(frames.size());
    last = label;
}

bool History::begin(const Store &store) {
    if (batch_active) {
        return false;
    }
    batch_before = store.snapshot();
    batch_active = true;
    batch_ops = 0;
    return true;
}

void History::note_batch() {
    if (batch_active) {
        batch_ops += 1;
    }
}

int History::commit(const Store &store) {
    if (!batch_active) {
        return -1;
    }
    Snapshot before = batch_before;
    int count = batch_ops;
    batch_active = false;
    batch_before.clear();
    batch_ops = 0;
    record("BATCH", before, store.snapshot());
    return count;
}

int History::rollback(Store &store) {
    if (!batch_active) {
        return -1;
    }
    int count = batch_ops;
    store.restore(batch_before);
    batch_active = false;
    batch_before.clear();
    batch_ops = 0;
    return count;
}

int History::undo(Store &store, int count) {
    int done = 0;
    while (count > 0 && pos > 0) {
        pos -= 1;
        store.restore(frames[pos].before);
        done += 1;
        count -= 1;
    }
    return done;
}

int History::redo(Store &store, int count) {
    int done = 0;
    while (count > 0 && pos < static_cast<int>(frames.size())) {
        store.restore(frames[pos].after);
        pos += 1;
        done += 1;
        count -= 1;
    }
    return done;
}

}  // namespace cse

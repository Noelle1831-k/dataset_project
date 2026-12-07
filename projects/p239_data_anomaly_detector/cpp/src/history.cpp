#include "app.hpp"

InverseOp makeSet(const std::string &ident, int value) {
    InverseOp op;
    op.kind = 0;
    op.id = ident;
    op.value = value;
    return op;
}

InverseOp makeDel(const std::string &ident) {
    InverseOp op;
    op.kind = 1;
    op.id = ident;
    op.value = 0;
    return op;
}

void historyInit(History &history) {
    history.frames.clear();
    history.limit = static_cast<std::size_t>(kHistoryLimit);
}

std::size_t histDepth(const History &history) {
    return history.frames.size();
}

void histPush(History &history, const std::vector<InverseOp> &ops) {
    if (ops.empty()) {
        return;
    }
    HistoryFrame frame;
    frame.ops = ops;
    history.frames.push_back(frame);
    while (history.frames.size() > history.limit) {
        history.frames.erase(history.frames.begin());
    }
}

void histReplay(Dataset &dataset, const HistoryFrame &frame) {
    int index = static_cast<int>(frame.ops.size()) - 1;
    while (index >= 0) {
        const InverseOp &op = frame.ops[static_cast<std::size_t>(index)];
        if (op.kind == 0) {
            dsPut(dataset, op.id, op.value);
        } else {
            dsRemove(dataset, op.id);
        }
        index -= 1;
    }
    dsTouch(dataset);
}

int histUndo(Dataset &dataset, History &history) {
    if (history.frames.empty()) {
        return -1;
    }
    HistoryFrame frame = history.frames.back();
    history.frames.pop_back();
    histReplay(dataset, frame);
    return static_cast<int>(frame.ops.size());
}

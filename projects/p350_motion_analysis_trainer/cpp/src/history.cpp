#include "app.hpp"

History::History() {
}

void History::reset() {
    ops.clear();
}

int History::size() const {
    return (int)ops.size();
}

void History::pushDelete(int id) {
    UndoOp op;
    op.kind = 1;
    op.id = id;
    op.score = 0;
    op.frames = 0;
    push(op);
}

void History::pushUpdate(int id, int score, int frames) {
    UndoOp op;
    op.kind = 2;
    op.id = id;
    op.score = score;
    op.frames = frames;
    push(op);
}

void History::pushAdd(const Record &rec) {
    UndoOp op;
    op.kind = 3;
    op.id = rec.id;
    op.athlete = rec.athlete;
    op.sport = rec.sport;
    op.score = rec.score;
    op.frames = rec.frames;
    push(op);
}

void History::push(const UndoOp &op) {
    if ((int)ops.size() >= HISTORY_CAP) {
        ops.erase(ops.begin());
    }
    ops.push_back(op);
}

std::string History::undo(Store &store) {
    if (ops.empty()) {
        return "ERR EMPTY_HISTORY";
    }
    UndoOp op = ops.back();
    ops.pop_back();
    if (op.kind == 1) {
        store.remove(op.id);
    } else if (op.kind == 2) {
        Record *rec = store.get(op.id);
        if (rec != nullptr) {
            rec->score = op.score;
            rec->frames = op.frames;
        }
    } else {
        Record rec;
        rec.id = op.id;
        rec.athlete = op.athlete;
        rec.sport = op.sport;
        rec.score = op.score;
        rec.frames = op.frames;
        Record grown = rec;
        store.insert(grown);
    }
    return "OK UNDO " + std::to_string(op.id);
}

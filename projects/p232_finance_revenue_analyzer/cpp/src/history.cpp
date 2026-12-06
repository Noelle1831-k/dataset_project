#include "app.hpp"

using namespace std;

static void restoreUpdate(Store &store, const UndoRec &rec) {
    Source *source = storeFind(store, rec.id);
    if (source == nullptr) {
        return;
    }
    source->category = rec.category;
    source->target = rec.target;
}

static void restoreTarget(Store &store, const UndoRec &rec) {
    Source *source = storeFind(store, rec.id);
    if (source == nullptr) {
        return;
    }
    source->target = rec.target;
}

static void restoreBook(Store &store, const UndoRec &rec) {
    Source *source = storeFind(store, rec.id);
    if (source == nullptr) {
        return;
    }
    source->total -= rec.amount;
    if (source->total < 0) {
        source->total = 0;
    }
    source->count -= rec.count;
    if (source->count < 0) {
        source->count = 0;
    }
}

static void restoreUnbook(Store &store, const UndoRec &rec) {
    Source *source = storeFind(store, rec.id);
    if (source == nullptr) {
        return;
    }
    source->total += rec.amount;
    source->count += rec.count;
}

bool historyUndo(Store &store, string &op, string &id) {
    UndoRec rec;
    if (!storePop(store, rec)) {
        return false;
    }
    if (rec.kind == "create") {
        storeRemove(store, rec.id);
    } else if (rec.kind == "update") {
        restoreUpdate(store, rec);
    } else if (rec.kind == "target") {
        restoreTarget(store, rec);
    } else if (rec.kind == "book") {
        restoreBook(store, rec);
    } else if (rec.kind == "unbook") {
        restoreUnbook(store, rec);
    } else {
        return false;
    }
    op = rec.op;
    id = rec.id;
    return true;
}

int historyDepth(Store &store) {
    return static_cast<int>(store.history.size());
}

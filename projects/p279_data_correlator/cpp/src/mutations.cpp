#include "app.hpp"

std::string handleCreate(Store &store, History &hist,
                         const std::vector<std::string> &toks) {
    if (toks.size() != 3) {
        return ERR_SYNTAX;
    }
    if (!validName(toks[1]) || !validName(toks[2])) {
        return ERR_ARG;
    }
    if (store.find(toks[1]) != NULL) {
        return ERR_EXISTS;
    }
    if (store.atLimit()) {
        return ERR_LIMIT;
    }
    store.create(toks[1], toks[2]);
    UndoRec rec;
    rec.kind = KIND_CREATE;
    rec.ds = toks[1];
    rec.idx = 0;
    rec.x = 0;
    rec.y = 0;
    hist.push(rec);
    return "OK " + toks[1];
}

std::string handleAdd(Store &store, History &hist,
                      const std::vector<std::string> &toks) {
    if (toks.size() != 4) {
        return ERR_SYNTAX;
    }
    Dataset *item = store.find(toks[1]);
    if (item == NULL) {
        return ERR_NO_DS;
    }
    int x = 0;
    int y = 0;
    if (!parseCoord(toks[2], x) || !parseCoord(toks[3], y)) {
        return ERR_ARG;
    }
    if (item->size() >= MAX_POINTS) {
        return ERR_FULL;
    }
    item->xs.push_back(x);
    item->ys.push_back(y);
    UndoRec rec;
    rec.kind = KIND_ADD;
    rec.ds = toks[1];
    rec.idx = 0;
    rec.x = x;
    rec.y = y;
    hist.push(rec);
    return "OK " + std::to_string(item->size());
}

std::string handleDel(Store &store, History &hist,
                      const std::vector<std::string> &toks) {
    if (toks.size() != 3) {
        return ERR_SYNTAX;
    }
    Dataset *item = store.find(toks[1]);
    if (item == NULL) {
        return ERR_NO_DS;
    }
    int idx = 0;
    if (!parsePositive(toks[2], 1, MAX_POINTS, idx)) {
        return ERR_ARG;
    }
    if (idx > item->size()) {
        return ERR_RANGE;
    }
    int pos = idx - 1;
    int x = item->xs[pos];
    int y = item->ys[pos];
    item->xs.erase(item->xs.begin() + pos);
    item->ys.erase(item->ys.begin() + pos);
    UndoRec rec;
    rec.kind = KIND_DEL;
    rec.ds = toks[1];
    rec.idx = pos;
    rec.x = x;
    rec.y = y;
    hist.push(rec);
    return "OK " + std::to_string(item->size());
}

std::string handleUndo(Store &store, History &hist,
                       const std::vector<std::string> &toks) {
    if (toks.size() != 1) {
        return ERR_SYNTAX;
    }
    UndoRec rec;
    if (!hist.pop(rec)) {
        return ERR_EMPTY;
    }
    return applyUndo(store, rec);
}

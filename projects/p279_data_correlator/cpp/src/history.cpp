#include "app.hpp"

const char *KIND_CREATE = "CREATE";
const char *KIND_ADD = "ADD";
const char *KIND_DEL = "DEL";

std::string applyUndo(Store &store, const UndoRec &rec) {
    if (rec.kind == KIND_CREATE) {
        store.drop(rec.ds);
        return "OK CREATE " + rec.ds;
    }
    Dataset *item = store.find(rec.ds);
    if (rec.kind == KIND_ADD) {
        if (item != NULL && item->size() > 0) {
            item->xs.pop_back();
            item->ys.pop_back();
        }
        return "OK ADD " + rec.ds;
    }
    if (item != NULL && rec.idx >= 0 && rec.idx <= item->size()) {
        item->xs.insert(item->xs.begin() + rec.idx, rec.x);
        item->ys.insert(item->ys.begin() + rec.idx, rec.y);
    }
    return "OK DEL " + rec.ds;
}

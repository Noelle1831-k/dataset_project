#include "app.hpp"

using namespace std;
using namespace jam;

namespace jam {

void History::push(const UndoRecord &record) {
    records.push_back(record);
    if ((int)records.size() > MAX_UNDO) {
        records.erase(records.begin());
    }
}

bool History::pop(UndoRecord &out) {
    if (records.empty()) {
        return false;
    }
    out = records.back();
    records.pop_back();
    return true;
}

int History::size() const {
    return (int)records.size();
}

bool applyInverse(Store &store, const UndoRecord &record) {
    if (record.op == "ADD") {
        Track dropped;
        store.remove(record.id, dropped);
        return true;
    }
    if (record.op == "SET") {
        Track *track = store.get(record.id);
        if (track == nullptr) {
            return false;
        }
        if (record.field == "instrument") {
            track->instrument = record.prevText;
        } else {
            setFieldInt(*track, record.field, record.prev);
        }
        return true;
    }
    if (record.op == "DEL") {
        return store.add(record.track);
    }
    return false;
}

vector<string> doUndo(Store &store, History &hist, const vector<string> &tokens) {
    if (tokens.size() != 1) {
        return {string("ERR ") + ERR_SYNTAX};
    }
    UndoRecord record;
    if (!hist.pop(record)) {
        return {string("ERR ") + ERR_EMPTY};
    }
    applyInverse(store, record);
    return {"OK UNDO"};
}

}  // namespace jam

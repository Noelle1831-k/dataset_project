#include "app.hpp"

using namespace std;

static const size_t LOG_LIMIT = 4096;

void UndoLog::push(const string &kind, const string &tid, ll prevA, ll prevB) {
    if (records.size() >= LOG_LIMIT) {
        records.erase(records.begin());
    }
    Record record;
    record.kind = kind;
    record.tid = tid;
    record.prevA = prevA;
    record.prevB = prevB;
    records.push_back(record);
}

int UndoLog::depth() const {
    return (int)records.size();
}

string UndoLog::undo(Store &store) {
    if (records.empty()) {
        return "ERR EMPTY";
    }
    Record record = records.back();
    records.pop_back();
    Track *track = store.raw(record.tid);
    if (track == NULL) {
        return "ERR NOENT";
    }
    if (record.kind == "load") {
        track->cues.clear();
        track->state = DROPPED;
    } else if (record.kind == "cue") {
        if (track->cues.empty()) {
            return "ERR EMPTY";
        }
        track->cues.pop_back();
    } else if (record.kind == "shift") {
        track->offset = record.prevA;
    } else if (record.kind == "drift") {
        track->bp = (int)record.prevB;
    } else if (record.kind == "drop") {
        track->state = ACTIVE;
    } else {
        return "ERR ARGS";
    }
    return "OK " + to_string(records.size());
}

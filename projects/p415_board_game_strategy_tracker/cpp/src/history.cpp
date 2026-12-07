#include "app.hpp"

using namespace std;

void histReset(History &hist) {
    hist.records.clear();
}

void histRecord(History &hist, const string &op, const Play &play) {
    Record record;
    record.op = op;
    record.play = play;
    hist.records.push_back(record);
}

long long histDepth(const History &hist) {
    return (long long)hist.records.size();
}

long long applyInverse(Store &st, const Record &record) {
    const string &op = record.op;
    const Play &play = record.play;
    if (op == "ADD") {
        long long idx = storeIndexOf(st, play.id);
        if (idx < 0) {
            return 0;
        }
        storeRemoveAt(st, idx);
        return 1;
    }
    if (op == "UPD") {
        long long idx = storeIndexOf(st, play.id);
        if (idx < 0) {
            return 0;
        }
        st.plays[idx].points = play.points;
        st.plays[idx].risk = play.risk;
        return 1;
    }
    if (op == "DEL") {
        if (storeHas(st, play.id)) {
            return 0;
        }
        if (storeAtCapacity(st)) {
            return 0;
        }
        storeInsert(st, play);
        return 1;
    }
    return 0;
}

bool undoApply(Store &st, History &hist, long long k, long long &reverted) {
    if (k < 1 || k > histDepth(hist)) {
        return false;
    }
    reverted = 0;
    long long remaining = k;
    while (remaining > 0) {
        if (hist.records.empty()) {
            break;
        }
        Record record = hist.records.back();
        hist.records.pop_back();
        reverted += applyInverse(st, record);
        remaining -= 1;
    }
    return true;
}

string doUndo(Store &st, History &hist, const vector<string> &fields) {
    if (fields.size() != 2) {
        return errCode("SYNTAX");
    }
    long long k = 0;
    if (!parseStrictInt(fields[1], k)) {
        return errCode("ARG");
    }
    if (k < 1 || k > 100000) {
        return errCode("RANGE");
    }
    long long reverted = 0;
    if (!undoApply(st, hist, k, reverted)) {
        return errCode("UNDO");
    }
    return "OK UNDO " + to_string(reverted);
}

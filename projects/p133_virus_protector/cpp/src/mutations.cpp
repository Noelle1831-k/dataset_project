#include "app.hpp"

using namespace std;

Mutations::Mutations(Store &storeRef, History &historyRef) : store(storeRef), history(historyRef) {
}

string Mutations::scan(const string &ident, const string &name, int severity, long long size) {
    if (store.contains(ident)) {
        return "ERR EXISTS";
    }
    store.add(ident, name, severity, size);
    history.recordCreate(ident);
    return "OK SCAN " + ident;
}

string Mutations::update(const string &ident, int severity, long long size) {
    Threat *threat = store.find(ident);
    if (threat == nullptr) {
        return "ERR NOT_FOUND";
    }
    if (threat->status == STATUS_REMOVED) {
        return "ERR TRANSITION";
    }
    history.recordChange(*threat);
    threat->severity = severity;
    threat->size = size;
    return "OK UPDATE " + ident + " " + to_string(severity) + " " + to_string(size);
}

string Mutations::isolate(const string &ident) {
    Threat *threat = store.find(ident);
    if (threat == nullptr) {
        return "ERR NOT_FOUND";
    }
    if (threat->status != STATUS_DETECTED) {
        return "ERR TRANSITION";
    }
    history.recordChange(*threat);
    threat->status = STATUS_QUARANTINED;
    return "OK ISOLATE " + ident;
}

string Mutations::purge(const string &ident) {
    Threat *threat = store.find(ident);
    if (threat == nullptr) {
        return "ERR NOT_FOUND";
    }
    if (threat->status == STATUS_REMOVED) {
        return "ERR TRANSITION";
    }
    history.recordChange(*threat);
    threat->status = STATUS_REMOVED;
    return "OK PURGE " + ident;
}

string Mutations::undo(int count) {
    if (!history.canUndo(count)) {
        return "ERR UNDO_RANGE";
    }
    history.undo(store, count);
    return "OK UNDO " + to_string(count);
}

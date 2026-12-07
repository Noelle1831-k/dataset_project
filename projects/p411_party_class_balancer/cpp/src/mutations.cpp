#include "app.hpp"
using namespace std;

string handleClass(Store &store, History &history, const vector<string> &tokens) {
    if (tokens.size() != 6) { return "ERR SYNTAX"; }
    const string &ident = tokens[1];
    const string &role = tokens[2];
    if (!validId(ident)) { return "ERR ID"; }
    if (!validRole(role)) { return "ERR ROLE"; }
    long long power = 0;
    long long cost = 0;
    long long synergy = 0;
    if (!parseInteger(tokens[3], 0, 1000, power) ||
        !parseInteger(tokens[4], 0, 1000, cost) ||
        !parseInteger(tokens[5], 0, 200, synergy)) {
        return "ERR RANGE";
    }
    ClassRec *old = store.get(ident);
    if (old == nullptr) {
        if (store.count() >= MAX_CLASSES) { return "ERR ROSTER_FULL"; }
        ClassRec rec{ident, role, power, cost, synergy};
        store.put(rec);
        historyPush(history, "ADD", rec, false);
        return "OK ADD " + ident;
    }
    ClassRec snap = *old;
    historyPush(history, "UPDATE", snap, true);
    store.put(ClassRec{ident, role, power, cost, synergy});
    return "OK UPDATE " + ident;
}

string handleRemove(Store &store, History &history, const vector<string> &tokens) {
    if (tokens.size() != 2) { return "ERR SYNTAX"; }
    const string &ident = tokens[1];
    if (!validId(ident)) { return "ERR ID"; }
    ClassRec *old = store.get(ident);
    if (old == nullptr) { return "ERR NOT_FOUND"; }
    ClassRec snap = *old;
    historyPush(history, "REMOVE", snap, true);
    store.remove(ident);
    return "OK REMOVE " + ident;
}

bool mutate(Store &store, History &history, const vector<string> &tokens, string &out) {
    if (tokens[0] == "CLASS") { out = handleClass(store, history, tokens); return true; }
    if (tokens[0] == "REMOVE") { out = handleRemove(store, history, tokens); return true; }
    if (tokens[0] == "UNDO") { out = handleUndo(store, history); return true; }
    return false;
}

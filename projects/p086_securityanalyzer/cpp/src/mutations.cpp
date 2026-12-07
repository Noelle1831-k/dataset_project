#include "app.hpp"

using namespace std;

string cmdAsset(Store &store, UndoStack &hist, const vector<string> &args) {
    if (args.size() != 3) {
        return "ERR SYNTAX";
    }
    const string &aid = args[0];
    const string &name = args[1];
    if (!isId(aid) || !isId(name)) {
        return "ERR ARG";
    }
    int tier = 0;
    if (!parseBounded(args[2], 1, 5, tier)) {
        return "ERR ARG";
    }
    if (store.asset(aid) != NULL) {
        return "ERR EXISTS";
    }
    Asset asset;
    asset.aid = aid;
    asset.name = name;
    asset.tier = tier;
    store.addAsset(asset);
    hist.push("ASSET", aid);
    return "OK ASSET " + aid;
}

string cmdVuln(Store &store, UndoStack &hist, const vector<string> &args) {
    if (args.size() != 4) {
        return "ERR SYNTAX";
    }
    const string &vid = args[0];
    const string &aid = args[1];
    if (!isId(vid) || !isId(aid)) {
        return "ERR ARG";
    }
    int severity = 0;
    int scoreBp = 0;
    if (!parseBounded(args[2], 1, 4, severity)) {
        return "ERR ARG";
    }
    if (!parseBounded(args[3], 0, 10000, scoreBp)) {
        return "ERR ARG";
    }
    if (store.vuln(vid) != NULL) {
        return "ERR EXISTS";
    }
    if (store.asset(aid) == NULL) {
        return "ERR NOT_FOUND";
    }
    Vuln vuln;
    vuln.vid = vid;
    vuln.aid = aid;
    vuln.severity = severity;
    vuln.scoreBp = scoreBp;
    vuln.patched = 0;
    store.addVuln(vuln);
    hist.push("VULN", vid);
    return "OK VULN " + vid;
}

string cmdPatch(Store &store, UndoStack &hist, const vector<string> &args) {
    if (args.size() != 1) {
        return "ERR SYNTAX";
    }
    const string &vid = args[0];
    if (!isId(vid)) {
        return "ERR ARG";
    }
    Vuln *vuln = store.vuln(vid);
    if (vuln == NULL) {
        return "ERR NOT_FOUND";
    }
    if (vuln->patched == 1) {
        return "ERR ALREADY_PATCHED";
    }
    vuln->patched = 1;
    hist.push("PATCH", vid);
    return "OK PATCH " + vid;
}

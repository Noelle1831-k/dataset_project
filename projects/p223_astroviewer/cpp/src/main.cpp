#include "app.hpp"

#include <iostream>

using namespace std;

static const int VISIBLE_ALT_MIN = -90000;
static const int VISIBLE_ALT_MAX = 90000;
static const int MAG_CAP_MIN = -30000;
static const int MAG_CAP_MAX = 30000;
static const int RANK_MAX = 512;

static string render(const string &prefix, const vector<int> &ids) {
    if (ids.empty()) {
        return prefix + " 0";
    }
    string out = prefix + " " + to_string(ids.size());
    for (size_t i = 0; i < ids.size(); i += 1) {
        out += " " + to_string(ids[i]);
    }
    return out;
}

static bool wordOk(const string &tok) {
    if (tok.empty()) {
        return false;
    }
    return isLowerWord(lowerAscii(tok), 32);
}

static string cmdLoc(const vector<string> &tokens, AppState &state) {
    if (tokens.size() != 4) {
        return "ERR SYNTAX";
    }
    int lat = 0;
    int lon = 0;
    int utc = 0;
    if (!parseInteger(tokens[1], lat) || !parseInteger(tokens[2], lon) ||
        !parseInteger(tokens[3], utc)) {
        return "ERR ARG";
    }
    string err = configureObserver(state.observer, lat, lon, utc);
    if (!err.empty()) {
        return "ERR " + err;
    }
    return "OK LOC " + to_string(observerLst(state.observer));
}

static string cmdAdd(const vector<string> &tokens, AppState &state) {
    if (tokens.size() != 8) {
        return "ERR SYNTAX";
    }
    int oid = 0;
    int ra = 0;
    int dec = 0;
    int mag = 0;
    if (!parseInteger(tokens[1], oid) || !parseInteger(tokens[4], ra) ||
        !parseInteger(tokens[5], dec) || !parseInteger(tokens[6], mag)) {
        return "ERR ARG";
    }
    string kind = "";
    if (!parseKind(tokens[3], kind) || !wordOk(tokens[2]) || !wordOk(tokens[7])) {
        return "ERR ARG";
    }
    if (!inRange(oid, 1, MAX_ID)) {
        return "ERR RANGE";
    }
    if (!inRange(ra, 0, RA_MAX) || !inRange(dec, LAT_MIN, LAT_MAX)) {
        return "ERR RANGE";
    }
    if (!inRange(mag, MAG_CAP_MIN, MAG_CAP_MAX)) {
        return "ERR RANGE";
    }
    Object obj;
    obj.id = oid;
    obj.name = tokens[2];
    obj.kind = kind;
    obj.ra = ra;
    obj.dec = dec;
    obj.mag = mag;
    obj.cons = tokens[7];
    string err = addObject(state.catalog, state.history, obj);
    if (!err.empty()) {
        return "ERR " + err;
    }
    return "OK ADD " + to_string(oid);
}

static string cmdDel(const vector<string> &tokens, AppState &state) {
    if (tokens.size() != 2) {
        return "ERR SYNTAX";
    }
    int oid = 0;
    if (!parseInteger(tokens[1], oid)) {
        return "ERR ARG";
    }
    string err = deleteObject(state.catalog, state.history, oid);
    if (!err.empty()) {
        return "ERR " + err;
    }
    return "OK DEL " + to_string(oid);
}

static string cmdUpd(const vector<string> &tokens, AppState &state) {
    if (tokens.size() != 4) {
        return "ERR SYNTAX";
    }
    int oid = 0;
    if (!parseInteger(tokens[1], oid)) {
        return "ERR ARG";
    }
    string field = lowerAscii(tokens[2]);
    string text = tokens[3];
    bool hasInt = false;
    int ival = 0;
    if (field == "ra" || field == "dec" || field == "mag") {
        if (!parseInteger(text, ival)) {
            return "ERR ARG";
        }
        hasInt = true;
    } else if (field == "name" || field == "const") {
        if (!wordOk(text)) {
            return "ERR ARG";
        }
        text = lowerAscii(text);
    } else if (field == "kind") {
        string kind = "";
        if (!parseKind(text, kind)) {
            return "ERR ARG";
        }
        text = kind;
    } else {
        return "ERR ARG";
    }
    if (field == "const") {
        field = "cons";
    }
    string err = updateObject(state.catalog, state.history, oid, field, text, hasInt, ival);
    if (!err.empty()) {
        return "ERR " + err;
    }
    return "OK UPD " + to_string(oid);
}

static string cmdSearch(const vector<string> &tokens, AppState &state) {
    if (tokens.size() != 2) {
        return "ERR SYNTAX";
    }
    if (!wordOk(tokens[1])) {
        return "ERR ARG";
    }
    vector<int> hits = searchCatalog(state.catalog, tokens[1]);
    return render("RESULT", hits);
}

static string cmdVisible(const vector<string> &tokens, AppState &state) {
    if (tokens.size() != 3) {
        return "ERR SYNTAX";
    }
    int minAlt = 0;
    int maxMag = 0;
    if (!parseInteger(tokens[1], minAlt) || !parseInteger(tokens[2], maxMag)) {
        return "ERR ARG";
    }
    if (!inRange(minAlt, VISIBLE_ALT_MIN, VISIBLE_ALT_MAX)) {
        return "ERR RANGE";
    }
    if (!inRange(maxMag, MAG_CAP_MIN, MAG_CAP_MAX)) {
        return "ERR RANGE";
    }
    vector<int> ids = visibleCatalog(state.catalog, state.observer, minAlt, maxMag);
    return render("VISIBLE", ids);
}

static string cmdRank(const vector<string> &tokens, AppState &state) {
    if (tokens.size() != 2) {
        return "ERR SYNTAX";
    }
    int k = 0;
    if (!parseInteger(tokens[1], k)) {
        return "ERR ARG";
    }
    if (!inRange(k, 0, RANK_MAX)) {
        return "ERR RANGE";
    }
    vector<int> ids = rankCatalog(state.catalog, k);
    return render("RANK", ids);
}

static string cmdStats(const vector<string> &tokens, AppState &state) {
    if (tokens.size() != 1) {
        return "ERR SYNTAX";
    }
    return statsLine(state.catalog);
}

static string cmdUndo(const vector<string> &tokens, AppState &state) {
    if (tokens.size() != 1) {
        return "ERR SYNTAX";
    }
    if (!historyUndo(state.history, state.catalog)) {
        return "ERR NO_UNDO";
    }
    return "OK UNDO";
}

string dispatchLine(const string &line, AppState &state) {
    vector<string> tokens = tokenize(line);
    if (tokens.empty()) {
        return "";
    }
    string cmd = lowerAscii(tokens[0]);
    if (cmd == "quit") {
        return "QUIT";
    }
    if (cmd == "loc") {
        return cmdLoc(tokens, state);
    }
    if (cmd == "add") {
        return cmdAdd(tokens, state);
    }
    if (cmd == "del") {
        return cmdDel(tokens, state);
    }
    if (cmd == "upd") {
        return cmdUpd(tokens, state);
    }
    if (cmd == "search") {
        return cmdSearch(tokens, state);
    }
    if (cmd == "visible") {
        return cmdVisible(tokens, state);
    }
    if (cmd == "rank") {
        return cmdRank(tokens, state);
    }
    if (cmd == "stats") {
        return cmdStats(tokens, state);
    }
    if (cmd == "undo") {
        return cmdUndo(tokens, state);
    }
    return "ERR UNKNOWN";
}

int main(void) {
    AppState state;
    catalogInit(state.catalog);
    observerInit(state.observer);
    historyClear(state.history);
    string line = "";
    while (getline(cin, line)) {
        bool blank = true;
        for (size_t i = 0; i < line.size(); i += 1) {
            char ch = line[i];
            if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\v' && ch != '\f') {
                blank = false;
                break;
            }
        }
        if (blank) {
            continue;
        }
        string out = dispatchLine(line, state);
        if (out.empty()) {
            continue;
        }
        if (out == "QUIT") {
            break;
        }
        cout << out << "\n";
    }
    return 0;
}

#include "app.hpp"

using namespace std;

const long long MAG_MIN = 0;
const long long MAG_MAX = 10000;
const long long RA_MIN = 0;
const long long RA_MAX = 360000;
const long long DEC_MIN = -90000;
const long long DEC_MAX = 90000;

static bool parseCoords(const vector<string> &tokens, size_t base,
                        long long &mag, long long &ra, long long &dec) {
    if (!parseIntStrict(tokens[base], mag)) {
        return false;
    }
    if (!parseIntStrict(tokens[base + 1], ra)) {
        return false;
    }
    if (!parseIntStrict(tokens[base + 2], dec)) {
        return false;
    }
    return true;
}

static bool coordsValid(long long mag, long long ra, long long dec) {
    if (!inRange(mag, MAG_MIN, MAG_MAX)) {
        return false;
    }
    if (!inRange(ra, RA_MIN, RA_MAX)) {
        return false;
    }
    return inRange(dec, DEC_MIN, DEC_MAX);
}

string applyAdd(Store &store, const vector<string> &tokens) {
    if (tokens.size() != 7) {
        return "E_ARGS";
    }
    const string &sid = tokens[1];
    const string &name = tokens[2];
    const string &cons = tokens[6];
    if (!validToken(sid, ID_MAX_LEN) || !validToken(name, NAME_MAX_LEN)) {
        return "E_ARGS";
    }
    long long mag = 0;
    long long ra = 0;
    long long dec = 0;
    if (!parseCoords(tokens, 3, mag, ra, dec) || !validToken(cons, CONS_MAX_LEN)) {
        return "E_ARGS";
    }
    if (!coordsValid(mag, ra, dec)) {
        return "E_DOMAIN";
    }
    if (storeGet(store, sid) != NULL) {
        return "E_DUP";
    }
    Star star;
    star.sid = sid;
    star.name = name;
    star.mag = mag;
    star.ra = ra;
    star.dec = dec;
    star.cons = cons;
    storePut(store, star);
    Action action;
    action.kind = "ADD";
    action.star = star;
    action.hasPrevious = false;
    store.journal.push_back(action);
    return "";
}

string applyUpdate(Store &store, const vector<string> &tokens) {
    if (tokens.size() != 6) {
        return "E_ARGS";
    }
    const string &sid = tokens[1];
    const string &cons = tokens[5];
    if (!validToken(sid, ID_MAX_LEN) || !validToken(cons, CONS_MAX_LEN)) {
        return "E_ARGS";
    }
    long long mag = 0;
    long long ra = 0;
    long long dec = 0;
    if (!parseCoords(tokens, 2, mag, ra, dec)) {
        return "E_ARGS";
    }
    if (!coordsValid(mag, ra, dec)) {
        return "E_DOMAIN";
    }
    Star *old = storeGet(store, sid);
    if (old == NULL) {
        return "E_MISSING";
    }
    Star snapshot = *old;
    old->mag = mag;
    old->ra = ra;
    old->dec = dec;
    old->cons = cons;
    Star updated = *old;
    storePut(store, updated);
    Action action;
    action.kind = "UPDATE";
    action.star = updated;
    action.previous = snapshot;
    action.hasPrevious = true;
    store.journal.push_back(action);
    return "";
}

string applyDelete(Store &store, const vector<string> &tokens) {
    if (tokens.size() != 2) {
        return "E_ARGS";
    }
    const string &sid = tokens[1];
    if (!validToken(sid, ID_MAX_LEN)) {
        return "E_ARGS";
    }
    Star *old = storeGet(store, sid);
    if (old == NULL) {
        return "E_MISSING";
    }
    Star snapshot = *old;
    storeDrop(store, sid);
    Action action;
    action.kind = "DEL";
    action.star = snapshot;
    action.hasPrevious = false;
    store.journal.push_back(action);
    return "";
}

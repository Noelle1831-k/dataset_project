#include "app.hpp"

using namespace std;

vector<string> addHero(Store &store, History &history,
                       const vector<string> &args) {
    vector<string> out;
    if (args.size() != 6) {
        out.push_back("ERR ARGS");
        return out;
    }
    const string &hid = args[0];
    const string &role = args[1];
    if (!validId(hid)) {
        out.push_back("ERR ID");
        return out;
    }
    if (!validRole(role)) {
        out.push_back("ERR ROLE");
        return out;
    }
    ParseInt atk = parseInteger(args[2]);
    ParseInt dfn = parseInteger(args[3]);
    ParseInt util = parseInteger(args[4]);
    if (!(atk.ok && dfn.ok && util.ok)) {
        out.push_back("ERR STAT");
        return out;
    }
    if (!(statOk(atk.value) && statOk(dfn.value) && statOk(util.value))) {
        out.push_back("ERR STAT");
        return out;
    }
    if (!validName(args[5])) {
        out.push_back("ERR NAME");
        return out;
    }
    if (storeFind(store, hid) != NULL) {
        out.push_back("ERR DUP");
        return out;
    }
    if ((int)store.heroes.size() >= MAX_HEROES) {
        out.push_back("ERR FULL");
        return out;
    }
    Hero hero;
    hero.hid = hid;
    hero.role = role;
    hero.atk = atk.value;
    hero.dfn = dfn.value;
    hero.util = util.value;
    hero.name = args[5];
    historyRecord(history, store);
    storeAdd(store, hero);
    out.push_back("OK ADD " + hid);
    return out;
}

vector<string> updateHero(Store &store, History &history,
                          const vector<string> &args) {
    vector<string> out;
    if (args.size() != 3) {
        out.push_back("ERR ARGS");
        return out;
    }
    const string &hid = args[0];
    const string &field = args[1];
    const string &value = args[2];
    if (!validId(hid)) {
        out.push_back("ERR ID");
        return out;
    }
    Hero *hero = storeFind(store, hid);
    if (hero == NULL) {
        out.push_back("ERR NOENT");
        return out;
    }
    if (field == "role") {
        if (!validRole(value)) {
            out.push_back("ERR ROLE");
            return out;
        }
        historyRecord(history, store);
        hero->role = value;
    } else if (field == "name") {
        if (!validName(value)) {
            out.push_back("ERR NAME");
            return out;
        }
        historyRecord(history, store);
        hero->name = value;
    } else if (field == "atk" || field == "defn" || field == "util") {
        ParseInt parsed = parseInteger(value);
        if (!parsed.ok || !statOk(parsed.value)) {
            out.push_back("ERR STAT");
            return out;
        }
        historyRecord(history, store);
        if (field == "atk") {
            hero->atk = parsed.value;
        } else if (field == "defn") {
            hero->dfn = parsed.value;
        } else {
            hero->util = parsed.value;
        }
    } else {
        out.push_back("ERR FIELD");
        return out;
    }
    clearFormation(store);
    out.push_back("OK UPD " + hid + " " + field);
    return out;
}

vector<string> deleteHero(Store &store, History &history,
                          const vector<string> &args) {
    vector<string> out;
    if (args.size() != 1) {
        out.push_back("ERR ARGS");
        return out;
    }
    const string &hid = args[0];
    if (!validId(hid)) {
        out.push_back("ERR ID");
        return out;
    }
    if (storeFind(store, hid) == NULL) {
        out.push_back("ERR NOENT");
        return out;
    }
    historyRecord(history, store);
    storeRemove(store, hid);
    out.push_back("OK DEL " + hid);
    return out;
}

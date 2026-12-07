#include "app.hpp"

using namespace std;

const char *doAdd(Store &s, const vector<string> &toks) {
    if (toks.size() != 6) {
        return "E_ARG";
    }
    if (!validId(toks[1])) {
        return "E_ID";
    }
    string kind;
    if (!parseKind(toks[2], kind)) {
        return "E_KIND";
    }
    if (!validCategory(toks[3])) {
        return "E_CAT";
    }
    long long amount = 0;
    if (!parseAmount(toks[4], amount)) {
        return "E_AMOUNT";
    }
    int day = 0;
    if (!parseDay(toks[5], day)) {
        return "E_DAY";
    }
    if (storeFind(s, toks[1]) != NULL) {
        return "E_DUP";
    }
    Entity ent;
    ent.eid = toks[1];
    ent.kind = kind;
    ent.cat = toks[3];
    ent.amount = amount;
    ent.day = day;
    if (!storeInsert(s, ent)) {
        return "E_CAP";
    }
    histPushAdd(s, ent);
    return NULL;
}

const char *doUpdate(Store &s, const vector<string> &toks) {
    if (toks.size() != 6) {
        return "E_ARG";
    }
    if (!validId(toks[1])) {
        return "E_ID";
    }
    Entity *old = storeFind(s, toks[1]);
    if (old == NULL) {
        return "E_ID";
    }
    string kind;
    if (!parseKind(toks[2], kind)) {
        return "E_KIND";
    }
    if (!validCategory(toks[3])) {
        return "E_CAT";
    }
    long long amount = 0;
    if (!parseAmount(toks[4], amount)) {
        return "E_AMOUNT";
    }
    int day = 0;
    if (!parseDay(toks[5], day)) {
        return "E_DAY";
    }
    Entity before = *old;
    histPushUpdate(s, before);
    old->kind = kind;
    old->cat = toks[3];
    old->amount = amount;
    old->day = day;
    return NULL;
}

const char *doDel(Store &s, const vector<string> &toks) {
    if (toks.size() != 3) {
        return "E_ARG";
    }
    if (!validId(toks[1])) {
        return "E_ID";
    }
    Entity *ent = storeFind(s, toks[1]);
    if (ent == NULL) {
        return "E_ID";
    }
    Entity before = *ent;
    histPushDel(s, before);
    storeRemove(s, toks[1]);
    return NULL;
}

const char *doLimit(Store &s, const vector<string> &toks) {
    if (toks.size() != 3) {
        return "E_ARG";
    }
    if (!validCategory(toks[1])) {
        return "E_CAT";
    }
    long long cents = 0;
    if (!parseLimit(toks[2], cents)) {
        return "E_AMOUNT";
    }
    bool had = s.limits.find(toks[1]) != s.limits.end();
    long long old = limitOf(s, toks[1]);
    histPushLimit(s, toks[1], old, had);
    if (!setLimit(s, toks[1], cents)) {
        s.history.pop_back();
        return "E_CAP";
    }
    return NULL;
}

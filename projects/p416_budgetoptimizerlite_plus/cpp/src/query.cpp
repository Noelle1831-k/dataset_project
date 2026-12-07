#include "app.hpp"

using namespace std;

static bool matches(const Entity &ent, const string &kindFilter, long long lo, long long hi) {
    if (ent.amount < lo || ent.amount > hi) {
        return false;
    }
    return kindFilter == "all" || ent.kind == kindFilter;
}

static bool beforeRow(const Entity *a, const Entity *b) {
    if (a->amount != b->amount) {
        return a->amount > b->amount;
    }
    return a->eid < b->eid;
}

ListResult runList(Store &s, const vector<string> &toks) {
    ListResult res;
    res.err = NULL;
    if (toks.size() != 4) {
        res.err = "E_ARG";
        return res;
    }
    string kindFilter = toks[1];
    if (kindFilter != "inc" && kindFilter != "exp" && kindFilter != "all") {
        res.err = "E_KIND";
        return res;
    }
    long long lo = 0;
    if (!parseBound(toks[2], lo)) {
        res.err = "E_ARG";
        return res;
    }
    long long hi = 0;
    if (!parseBound(toks[3], hi)) {
        res.err = "E_ARG";
        return res;
    }
    if (lo > hi) {
        res.err = "E_RANGE";
        return res;
    }
    vector<const Entity *> rows;
    map<string, Entity>::const_iterator it = s.items.begin();
    for (; it != s.items.end(); ++it) {
        if (matches(it->second, kindFilter, lo, hi)) {
            rows.push_back(&it->second);
        }
    }
    sort(rows.begin(), rows.end(), beforeRow);
    for (size_t i = 0; i < rows.size(); i += 1) {
        const Entity *ent = rows[i];
        string line = ent->eid + " " + ent->kind + " " + ent->cat + " " +
                      to_string(ent->amount) + " " + to_string(ent->day);
        res.lines.push_back(line);
    }
    res.lines.push_back("CNT " + to_string(rows.size()));
    return res;
}

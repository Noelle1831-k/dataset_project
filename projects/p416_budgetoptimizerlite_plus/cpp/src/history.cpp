#include "app.hpp"

using namespace std;

static void pushBase(Store &s, const string &op, const Entity &ent) {
    if (s.history.size() >= 4096) {
        return;
    }
    Rec rec;
    rec.op = op;
    rec.ent = ent;
    rec.cat = "";
    rec.oldLimit = 0;
    rec.had = 0;
    s.history.push_back(rec);
}

void histPushAdd(Store &s, const Entity &ent) {
    pushBase(s, "ADD", ent);
}

void histPushUpdate(Store &s, const Entity &before) {
    pushBase(s, "UPDATE", before);
}

void histPushDel(Store &s, const Entity &before) {
    pushBase(s, "DEL", before);
}

void histPushLimit(Store &s, const string &cat, long long old, bool had) {
    if (s.history.size() >= 4096) {
        return;
    }
    Rec rec;
    rec.op = "LIMIT";
    rec.cat = cat;
    rec.oldLimit = old;
    rec.had = had ? 1 : 0;
    s.history.push_back(rec);
}

int histDepth(const Store &s) {
    return (int)s.history.size();
}

int histUndo(Store &s, int n) {
    int applied = 0;
    while (applied < n && !s.history.empty()) {
        Rec rec = s.history.back();
        s.history.pop_back();
        if (rec.op == "ADD") {
            s.items.erase(rec.ent.eid);
        } else if (rec.op == "UPDATE") {
            s.items[rec.ent.eid] = rec.ent;
        } else if (rec.op == "DEL") {
            s.items[rec.ent.eid] = rec.ent;
        } else if (rec.op == "LIMIT") {
            if (rec.had != 0) {
                s.limits[rec.cat] = rec.oldLimit;
            } else {
                s.limits.erase(rec.cat);
            }
        }
        applied += 1;
    }
    return applied;
}

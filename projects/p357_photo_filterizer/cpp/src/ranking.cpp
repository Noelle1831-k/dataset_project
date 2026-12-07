#include "app.hpp"

#include <algorithm>

using namespace std;

static bool brighterFirst(const Scored &left, const Scored &right) {
    if (left.tone != right.tone) {
        return left.tone > right.tone;
    }
    return left.ident < right.ident;
}

vector<Scored> rankEntries(const Store &store, const vector<string> &ids) {
    vector<Scored> entries;
    for (size_t idx = 0; idx < ids.size(); idx += 1) {
        map<string, Image>::const_iterator it = store.items.find(ids[idx]);
        if (it == store.items.end()) {
            continue;
        }
        Scored entry;
        entry.tone = meanLuma(it->second);
        entry.ident = ids[idx];
        entries.push_back(entry);
    }
    sort(entries.begin(), entries.end(), brighterFirst);
    return entries;
}

string rankLine(const Store &store, const vector<string> &ids, int limit) {
    vector<Scored> entries = rankEntries(store, ids);
    int picked = static_cast<int>(entries.size());
    if (limit < picked) {
        picked = limit;
    }
    string line = "OK RANK " + to_string(picked);
    for (int idx = 0; idx < picked; idx += 1) {
        line += " " + entries[idx].ident + ":" + to_string(entries[idx].tone);
    }
    return line;
}

string listLine(const vector<string> &ids) {
    string line = "OK LIST " + to_string(ids.size());
    for (size_t idx = 0; idx < ids.size(); idx += 1) {
        line += " " + ids[idx];
    }
    return line;
}

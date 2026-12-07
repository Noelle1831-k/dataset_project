#include "app.hpp"

using namespace std;

vector<Unit> selectUnits(Store &store, const string &dim, bool filtered) {
    vector<Unit> records;
    if (filtered) {
        records = store.dimUnits(dim);
    } else {
        records = store.allUnits();
    }
    return sortUnits(records);
}

string formatUnit(const Unit &rec) {
    return rec.name + ":" + rec.dim + ":" + to_string(rec.factor) + ":" +
           to_string(rec.offset);
}

string listUnits(Store &store, const string &dim, bool filtered) {
    vector<Unit> records = selectUnits(store, dim, filtered);
    string out = "OK " + to_string(records.size());
    for (size_t i = 0; i < records.size(); i += 1) {
        out += " ";
        out += formatUnit(records[i]);
    }
    return out;
}

vector<Unit> scanFactor(Store &store, const string &dim, long long low,
                        long long high) {
    vector<Unit> hits;
    vector<Unit> ordered = selectUnits(store, dim, true);
    for (size_t i = 0; i < ordered.size(); i += 1) {
        if (ordered[i].factor >= low && ordered[i].factor <= high) {
            hits.push_back(ordered[i]);
        }
    }
    return hits;
}

int countMatches(Store &store, const string &dim, long long low, long long high) {
    int total = 0;
    vector<Unit> ordered = selectUnits(store, dim, true);
    for (size_t i = 0; i < ordered.size(); i += 1) {
        if (ordered[i].factor < low) {
            continue;
        }
        if (ordered[i].factor > high) {
            continue;
        }
        total += 1;
    }
    return total;
}

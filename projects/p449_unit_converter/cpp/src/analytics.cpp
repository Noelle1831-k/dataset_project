#include "app.hpp"

using namespace std;

int countUnits(Store &store) {
    int total = 0;
    vector<Unit> records = store.allUnits();
    for (size_t i = 0; i < records.size(); i += 1) {
        total += 1;
    }
    return total;
}

map<string, int> dimStats(Store &store) {
    map<string, int> groups;
    vector<Unit> records = store.allUnits();
    for (size_t i = 0; i < records.size(); i += 1) {
        groups[records[i].dim] += 1;
    }
    return groups;
}

void factorSpan(Store &store, long long *low, long long *high) {
    extremes(store.allUnits(), low, high);
}

string formatStats(Store &store, UnitHistory &hist) {
    int units = countUnits(store);
    int convs = hist.convCount();
    int dims = store.dimCount();
    long long low = 0;
    long long high = 0;
    factorSpan(store, &low, &high);
    char buf[256];
    snprintf(buf, sizeof(buf), "OK units=%d convs=%d undone=%d dims=%d minf=%lld maxf=%lld",
             units, convs, hist.undone, dims, low, high);
    return string(buf);
}

string formatDimReport(Store &store) {
    map<string, int> groups = dimStats(store);
    string out = "OK " + to_string(groups.size());
    for (map<string, int>::iterator it = groups.begin(); it != groups.end(); ++it) {
        out += " ";
        out += it->first;
        out += ":";
        out += to_string(it->second);
    }
    return out;
}

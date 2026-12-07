#include "app.hpp"
#include <algorithm>
#include <string>
#include <vector>

using namespace std;

static bool rankLess(const RankEntry &a, const RankEntry &b) {
    if (a.bps != b.bps) {
        return a.bps < b.bps;
    }
    return a.fid < b.fid;
}

vector<RankEntry> collectEntries(Store &store) {
    vector<RankEntry> entries;
    for (size_t i = 0; i < store.fileOrder.size(); i++) {
        const string &fid = store.fileOrder[i];
        SourceFile *src = store.getFile(fid);
        RankEntry entry;
        entry.fid = fid;
        entry.covered = store.covered(fid);
        entry.total = src->total;
        entry.bps = bpsOf(entry.covered, entry.total);
        entries.push_back(entry);
    }
    sort(entries.begin(), entries.end(), rankLess);
    return entries;
}

vector<string> rankReport(Store &store, const vector<string> &args) {
    vector<string> lines;
    if (args.size() != 1) {
        lines.push_back("ERR ARGS");
        return lines;
    }
    long long k = 0;
    if (!parseInteger(args[0], k)) {
        lines.push_back("ERR ARGS");
        return lines;
    }
    if (k < 0) {
        lines.push_back("ERR RANGE");
        return lines;
    }
    vector<RankEntry> entries = collectEntries(store);
    int limit = (k < (long long)entries.size()) ? (int)k : (int)entries.size();
    lines.push_back("RANK " + to_string(limit));
    for (int pos = 0; pos < limit; pos++) {
        RankEntry &entry = entries[pos];
        lines.push_back("R " + to_string(pos + 1) + " " + entry.fid + " " + to_string(entry.bps) +
                        " " + to_string(entry.covered) + "/" + to_string(entry.total));
    }
    lines.push_back(summaryLine(store));
    return lines;
}

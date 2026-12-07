#include "app.hpp"
#include <string>
#include <vector>

using namespace std;

string cmdFile(Store &store, Journal &journal, const vector<string> &args) {
    if (args.size() != 2) {
        return "ERR ARGS";
    }
    const string &fid = args[0];
    if (!validId(fid)) {
        return "ERR ARGS";
    }
    long long total = 0;
    if (!parseInteger(args[1], total)) {
        return "ERR ARGS";
    }
    if (total < 1 || total > MAX_LINES) {
        return "ERR RANGE";
    }
    if (store.getFile(fid) != NULL) {
        return "ERR DUP";
    }
    store.addFile(fid, (int)total);
    journal.push("FILE", fid, "", 0, 0);
    return "OK FILE " + fid + " " + to_string(total);
}

string cmdTest(Store &store, Journal &journal, const vector<string> &args) {
    if (args.size() != 4) {
        return "ERR ARGS";
    }
    TestCase parsed;
    if (!parseTestArgs(args, parsed)) {
        return "ERR ARGS";
    }
    SourceFile *src = store.getFile(parsed.fid);
    if (src == NULL) {
        return "ERR NOENT";
    }
    if (!inLineBounds(parsed.lo, src->total) || !inLineBounds(parsed.hi, src->total)) {
        return "ERR RANGE";
    }
    if (parsed.lo > parsed.hi) {
        return "ERR RANGE";
    }
    if (store.getTest(parsed.tid) != NULL) {
        return "ERR DUP";
    }
    int covered = store.addTest(parsed.tid, parsed.fid, parsed.lo, parsed.hi);
    journal.push("TEST", parsed.tid, parsed.fid, parsed.lo, parsed.hi);
    return "OK TEST " + parsed.tid + " " + parsed.fid + " " + to_string(covered) + " " + to_string(src->total);
}

string cmdDrop(Store &store, Journal &journal, const vector<string> &args) {
    if (args.size() != 1 || !validId(args[0])) {
        return "ERR ARGS";
    }
    const string &tid = args[0];
    TestCase *test = store.getTest(tid);
    if (test == NULL) {
        return "ERR NOENT";
    }
    string fid = test->fid;
    int lo = test->lo;
    int hi = test->hi;
    bool found = false;
    store.removeTest(tid, found);
    journal.push("DROP", tid, fid, lo, hi);
    SourceFile *src = store.getFile(fid);
    return "OK DROP " + tid + " " + to_string(store.covered(fid)) + " " + to_string(src->total);
}

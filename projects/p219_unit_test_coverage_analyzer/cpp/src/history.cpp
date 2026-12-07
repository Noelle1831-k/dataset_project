#include "app.hpp"
#include <string>

using namespace std;

JournalEntry::JournalEntry() {
    lo = 0;
    hi = 0;
}

JournalEntry::JournalEntry(const string &k, const string &t, const string &f, int a, int b) {
    kind = k;
    target = t;
    fid = f;
    lo = a;
    hi = b;
}

void Journal::push(const string &kind, const string &target, const string &fid, int lo, int hi) {
    if ((int)entries.size() >= JOURNAL_LIMIT) {
        entries.erase(entries.begin());
    }
    entries.push_back(JournalEntry(kind, target, fid, lo, hi));
}

JournalEntry Journal::pop() {
    JournalEntry last = entries.back();
    entries.pop_back();
    return last;
}

int Journal::size() const {
    return (int)entries.size();
}

string undoCommand(Store &store, Journal &journal) {
    if (journal.entries.empty()) {
        return "ERR NOHIST";
    }
    JournalEntry last = journal.entries.back();
    if (last.kind == "FILE") {
        if (store.hasTests(last.target)) {
            return "ERR BUSY";
        }
        store.removeFile(last.target);
        journal.pop();
        return "OK UNDO FILE " + last.target;
    }
    if (last.kind == "TEST") {
        bool found = false;
        store.removeTest(last.target, found);
        if (!found) {
            return "ERR BUSY";
        }
        journal.pop();
        return "OK UNDO TEST " + last.target;
    }
    if (store.getTest(last.target) != NULL) {
        return "ERR BUSY";
    }
    if (store.getFile(last.fid) == NULL) {
        return "ERR NOENT";
    }
    store.restoreTest(last.target, last.fid, last.lo, last.hi);
    journal.pop();
    return "OK UNDO DROP " + last.target;
}

#include "app.hpp"
#include <algorithm>
#include <vector>
#include <string>

using namespace std;

SourceFile::SourceFile(const string &id, int lines) {
    fid = id;
    total = lines;
}

TestCase::TestCase() {
    lo = 0;
    hi = 0;
}

TestCase::TestCase(const string &id, const string &file, int a, int b) {
    tid = id;
    fid = file;
    lo = a;
    hi = b;
}

Store::Store() {
    grandTotal = 0;
}

int intervalLen(const vector<Interval> &intervals) {
    int total = 0;
    for (size_t i = 0; i < intervals.size(); i++) {
        total += intervals[i].hi - intervals[i].lo + 1;
    }
    return total;
}

int mergeInterval(vector<Interval> &intervals, int lo, int hi) {
    vector<Interval> result;
    bool placed = false;
    for (size_t i = 0; i < intervals.size(); i++) {
        Interval cur = intervals[i];
        if (cur.hi + 1 < lo) {
            result.push_back(cur);
            continue;
        }
        if (hi + 1 < cur.lo) {
            if (!placed) {
                result.push_back(Interval{lo, hi});
                placed = true;
            }
            result.push_back(cur);
            continue;
        }
        if (cur.lo < lo) {
            lo = cur.lo;
        }
        if (cur.hi > hi) {
            hi = cur.hi;
        }
    }
    if (!placed) {
        result.push_back(Interval{lo, hi});
    }
    intervals = result;
    return intervalLen(intervals);
}

SourceFile *Store::getFile(const string &fid) {
    map<string, SourceFile>::iterator it = files.find(fid);
    if (it == files.end()) {
        return NULL;
    }
    return &it->second;
}

void Store::addFile(const string &fid, int total) {
    files.insert(make_pair(fid, SourceFile(fid, total)));
    fileOrder.push_back(fid);
    grandTotal += total;
}

bool Store::removeFile(const string &fid) {
    SourceFile *src = getFile(fid);
    if (src == NULL) {
        return false;
    }
    grandTotal -= src->total;
    files.erase(fid);
    vector<string>::iterator it = find(fileOrder.begin(), fileOrder.end(), fid);
    if (it != fileOrder.end()) {
        fileOrder.erase(it);
    }
    return true;
}

TestCase *Store::getTest(const string &tid) {
    map<string, TestCase>::iterator it = tests.find(tid);
    if (it == tests.end()) {
        return NULL;
    }
    return &it->second;
}

bool Store::hasTests(const string &fid) const {
    map<string, TestCase>::const_iterator it = tests.begin();
    for (; it != tests.end(); ++it) {
        if (it->second.fid == fid) {
            return true;
        }
    }
    return false;
}

int Store::addTest(const string &tid, const string &fid, int lo, int hi) {
    tests.insert(make_pair(tid, TestCase(tid, fid, lo, hi)));
    SourceFile *src = getFile(fid);
    return mergeInterval(src->intervals, lo, hi);
}

int Store::restoreTest(const string &tid, const string &fid, int lo, int hi) {
    tests.insert(make_pair(tid, TestCase(tid, fid, lo, hi)));
    SourceFile *src = getFile(fid);
    return mergeInterval(src->intervals, lo, hi);
}

TestCase Store::removeTest(const string &tid, bool &found) {
    map<string, TestCase>::iterator it = tests.find(tid);
    if (it == tests.end()) {
        found = false;
        return TestCase();
    }
    TestCase test = it->second;
    tests.erase(it);
    rebuild(test.fid);
    found = true;
    return test;
}

int Store::rebuild(const string &fid) {
    SourceFile *src = getFile(fid);
    vector<TestCase> live;
    map<string, TestCase>::iterator it = tests.begin();
    for (; it != tests.end(); ++it) {
        if (it->second.fid == fid) {
            live.push_back(it->second);
        }
    }
    for (size_t i = 0; i + 1 < live.size(); i++) {
        for (size_t j = 0; j + 1 < live.size() - i; j++) {
            if (live[j].lo > live[j + 1].lo) {
                TestCase tmp = live[j];
                live[j] = live[j + 1];
                live[j + 1] = tmp;
            }
        }
    }
    src->intervals.clear();
    for (size_t i = 0; i < live.size(); i++) {
        mergeInterval(src->intervals, live[i].lo, live[i].hi);
    }
    return intervalLen(src->intervals);
}

int Store::covered(const string &fid) {
    SourceFile *src = getFile(fid);
    return intervalLen(src->intervals);
}

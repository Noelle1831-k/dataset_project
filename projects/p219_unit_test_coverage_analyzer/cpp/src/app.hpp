#ifndef APP_HPP
#define APP_HPP

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <string>
#include <vector>
#include <map>

const int MAX_ID_LEN = 24;
const int MAX_LINES = 100000;
const int JOURNAL_LIMIT = 8192;

struct Interval {
    int lo;
    int hi;
};

struct SourceFile {
    std::string fid;
    int total;
    std::vector<Interval> intervals;
    SourceFile(const std::string &id, int lines);
};

struct TestCase {
    std::string tid;
    std::string fid;
    int lo;
    int hi;
    TestCase();
    TestCase(const std::string &id, const std::string &file, int a, int b);
};

struct JournalEntry {
    std::string kind;
    std::string target;
    std::string fid;
    int lo;
    int hi;
    JournalEntry();
    JournalEntry(const std::string &k, const std::string &t, const std::string &f, int a, int b);
};

struct Journal {
    std::vector<JournalEntry> entries;
    void push(const std::string &kind, const std::string &target, const std::string &fid, int lo, int hi);
    JournalEntry pop();
    int size() const;
};

struct Store {
    std::map<std::string, SourceFile> files;
    std::vector<std::string> fileOrder;
    std::map<std::string, TestCase> tests;
    long long grandTotal;
    Store();
    SourceFile *getFile(const std::string &fid);
    void addFile(const std::string &fid, int total);
    bool removeFile(const std::string &fid);
    TestCase *getTest(const std::string &tid);
    bool hasTests(const std::string &fid) const;
    int addTest(const std::string &tid, const std::string &fid, int lo, int hi);
    int restoreTest(const std::string &tid, const std::string &fid, int lo, int hi);
    TestCase removeTest(const std::string &tid, bool &found);
    int rebuild(const std::string &fid);
    int covered(const std::string &fid);
};

std::vector<std::string> splitLine(const std::string &line);
bool parseInteger(const std::string &tok, long long &out);
bool validId(const std::string &tok);
bool inLineBounds(long long value, int total);
bool parseTestArgs(const std::vector<std::string> &args, TestCase &out);

int intervalLen(const std::vector<Interval> &intervals);
int mergeInterval(std::vector<Interval> &intervals, int lo, int hi);
void collectGaps(const SourceFile &src, std::vector<Interval> &gaps);

std::string cmdFile(Store &store, Journal &journal, const std::vector<std::string> &args);
std::string cmdTest(Store &store, Journal &journal, const std::vector<std::string> &args);
std::string cmdDrop(Store &store, Journal &journal, const std::vector<std::string> &args);
std::string undoCommand(Store &store, Journal &journal);

std::vector<std::string> coverageReport(Store &store, const std::vector<std::string> &args);
std::vector<std::string> gapReport(Store &store, const std::vector<std::string> &args);

int bpsOf(int covered, int total);
int medianInt(std::vector<int> values);
std::string summaryLine(Store &store);

struct RankEntry {
    std::string fid;
    int bps;
    int covered;
    int total;
};

std::vector<RankEntry> collectEntries(Store &store);
std::vector<std::string> rankReport(Store &store, const std::vector<std::string> &args);

#endif

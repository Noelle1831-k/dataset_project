#ifndef APP_HPP
#define APP_HPP

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <string>
#include <vector>

struct Record {
    std::string id;
    std::string mode;
    int dist = 0;
    int start = 0;
    int traffic = 0;
    int dur = 0;
    int actual = -1;
};

struct Store {
    std::vector<Record> items;
    int capacity = 200;
    int count() const;
    Record *get(const std::string &rid);
    bool has(const std::string &rid) const;
    bool insert(const Record &rec);
    void replace(const Record &rec);
    bool remove(const std::string &rid);
    std::vector<Record> all() const;
};

struct HistoryEntry {
    std::string kind;
    std::string id;
    Record rec;
    int prev = -1;
};

struct History {
    std::vector<HistoryEntry> entries;
    int limit = 256;
    int depth() const;
    void push(const HistoryEntry &entry);
    void recordAdd(const std::string &rid);
    void recordDelete(const Record &rec);
    void recordUpdate(const Record &rec);
    void recordDone(const std::string &rid, int prevActual);
    bool undo(Store &store, int &left);
};

namespace parser {
std::vector<std::string> tokenize(const std::string &line);
bool parseId(const std::string &tok, std::string &out, std::string &code);
bool parseInt(const std::string &tok, int lo, int hi, int &out, std::string &code);
bool parseMode(const std::string &tok, std::string &out, std::string &code);
bool modeOrAll(const std::string &tok, std::string &out, std::string &code);
std::string cmdWord(const std::string &tok);
}

namespace analytics {
int estimate(const std::string &mode, int dist, int start, int traffic);
bool hasDelay(const Record &rec);
int delayOf(const Record &rec);
struct Stats {
    int n;
    int total;
    int mean;
    int median;
    int maxv;
    int onTime;
    int delayed;
};
Stats collectStats(const std::vector<Record> &records);
std::string formatStats(const std::vector<Record> &records);
}

namespace query {
bool matches(const Record &rec, const std::string &mode);
std::vector<Record> select(const std::vector<Record> &records, const std::string &mode);
int countMode(const std::vector<Record> &records, const std::string &mode);
}

namespace ranking {
bool rankLess(const Record &a, const Record &b);
std::vector<Record> rank(const std::vector<Record> &records, int k);
std::string formatRank(const std::vector<Record> &ordered);
}

namespace mutations {
std::string handleAdd(Store &data, History &hist, const std::vector<std::string> &toks);
std::string handleUpd(Store &data, History &hist, const std::vector<std::string> &toks);
std::string handleDel(Store &data, History &hist, const std::vector<std::string> &toks);
std::string handleDone(Store &data, History &hist, const std::vector<std::string> &toks);
}

#endif

#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdint>
#include <iosfwd>
#include <map>
#include <string>
#include <vector>

constexpr int kCapacity = 500;
constexpr std::size_t kHistoryLimit = 2000;
constexpr long long kMaxSize = 1000000000LL;
constexpr int kMaxTop = 100000;
constexpr int kMaxUndo = 10000;
constexpr std::size_t kMaxNameLen = 32;
constexpr std::size_t kMaxDirLen = 24;

struct Entry {
    int eid;
    long long size;
    std::string name;
    std::string folder;
};

struct HistoryRecord {
    std::string kind;
    int eid;
    long long size;
    std::string name;
    std::string folder;
};

struct DirRow {
    std::string folder;
    int count;
    long long total;
    long long avg;
};

struct Store {
    std::map<int, Entry> entries;
    std::vector<int> order;
    std::map<std::string, int> keys;
    int nextId;
    long long touched;

    Store();
    int count() const;
    bool isFull() const;
    std::string keyFor(const std::string &name, const std::string &folder) const;
    bool hasKey(const std::string &name, const std::string &folder) const;
    int allocateId();
    void insert(const Entry &entry);
    Entry create(const std::string &name, long long size, const std::string &folder);
    Entry *get(int eid);
    bool remove(int eid);
    bool restore(const Entry &entry);
    bool setSize(int eid, long long size);
    void reclaim(int eid);
    std::vector<Entry> live() const;
};

struct History {
    std::vector<HistoryRecord> records;
    long long opsTotal;

    History();
    void push(const HistoryRecord &record);
    int depth() const;
    int undo(Store &store, int count);
};

std::vector<std::string> tokenize(const std::string &line);
bool validLabel(const std::string &text, std::size_t limit);
bool parseUint(const std::string &token, long long &out);
bool parseCount(const std::string &token, long long limit, int &out);
void classify(const std::string &line, std::string &verb, std::vector<std::string> &args);

std::string opAdd(Store &store, History &history, const std::string &name,
                  long long size, const std::string &folder);
std::string opUpdate(Store &store, History &history, int eid, long long size);
std::string opDelete(Store &store, History &history, int eid);
std::string opUndo(Store &store, History &history, int count);

bool matches(const Entry &entry, const std::string &folder, long long minKb);
std::vector<Entry> scan(const Store &store, const std::string &folder, long long minKb);
std::vector<std::string> listRows(const Store &store, const std::string &folder, long long minKb);

bool compareEntries(const Entry &left, const Entry &right);
std::vector<Entry> sortEntries(std::vector<Entry> rows);
std::vector<Entry> topEntries(const Store &store, int k);
std::vector<std::string> topRows(const Store &store, int k);

long long medianSize(std::vector<long long> sizes);
std::string statsLine(const Store &store);
std::vector<DirRow> groupDirs(const Store &store);
std::vector<std::string> dirsLines(const Store &store);

std::vector<std::string> dispatch(const std::string &verb, const std::vector<std::string> &args,
                                  Store &store, History &history);
int run(std::istream &input);

#endif

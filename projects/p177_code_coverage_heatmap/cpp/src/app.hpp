#ifndef APP_HPP
#define APP_HPP

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <map>
#include <set>
#include <vector>

struct Record {
    std::string fileId;
    std::string module;
    long long total;
    long long covered;
    Record() : total(0), covered(0) {}
};

struct Store {
    std::map<std::string, Record> files;
    std::map<std::string, std::set<std::string>> modules;
    Record *find(const std::string &fileId);
    void insert(const Record &rec);
    Record *remove(const std::string &fileId);
};

struct HistoryEntry {
    std::string kind;
    std::string id;
    bool hasPrev;
    Record prev;
    HistoryEntry() : hasPrev(false) {}
};

typedef std::vector<HistoryEntry> Journal;

struct Parsed {
    std::string command;
    std::vector<std::string> args;
};

Parsed parseCommand(const std::string &line);
bool isIntToken(const std::string &token);
long long toInt(const std::string &token);
bool validName(const std::string &token);
bool expectArgs(const std::vector<std::string> &args, size_t low, size_t high);

long long coverageBp(long long total, long long covered);
long long recordBp(const Record &rec);
std::string bandFor(long long bp);
std::vector<std::string> sortedIds(const Store &store);
std::vector<std::string> moduleIds(const Store &store, const std::string &module);
long long parsePositive(const std::string &token);
long long parseBounded(const std::string &token, long long low, long long high);
bool parseModule(const std::vector<std::string> &args, size_t index, std::string &out);

std::vector<std::string> handleAdd(Store &store, Journal &journal, const std::vector<std::string> &args);
std::vector<std::string> handleUpd(Store &store, Journal &journal, const std::vector<std::string> &args);
std::vector<std::string> handleDel(Store &store, Journal &journal, const std::vector<std::string> &args);

void pushEntry(Journal &journal, const std::string &kind, const std::string &id, const Record *prev);
int undo(Store &store, Journal &journal, long long n);

std::vector<std::string> handleList(Store &store, const std::vector<std::string> &args);
std::vector<std::string> handleRank(Store &store, const std::vector<std::string> &args);
std::vector<std::string> handleStats(Store &store, const std::vector<std::string> &args);
std::vector<std::string> handleHeat(Store &store, const std::vector<std::string> &args);

#endif

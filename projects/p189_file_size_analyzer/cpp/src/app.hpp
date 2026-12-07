#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <string>
#include <vector>

const long long MAX_SIZE = 1000000000000LL;
const long long MAX_COUNT = 1000000000LL;
const long long DEFAULT_CAPACITY = 100000LL;
const int MAX_ID_LEN = 16;
const int MAX_PATH_LEN = 200;

using Lines = std::vector<std::string>;

struct Record {
    std::string id;
    long long size;
    std::string path;
    std::string ext;
    long long seq;
};

struct Store {
    std::map<std::string, Record> records;
    long long capacity;
    long long order;
};

struct Action {
    std::string action;
    std::string id;
    long long size;
    std::string path;
};

struct History {
    std::vector<Action> entries;
};

struct ExtRow {
    long long total;
    std::string ext;
    long long count;
};

// parser
bool isDigit(char ch);
bool isAlpha(char ch);
bool isAlnum(char ch);
std::vector<std::string> tokenize(const std::string &line);
bool parseInteger(const std::string &text, long long &out);
bool parseSize(const std::string &text, long long &out);
bool parseCount(const std::string &text, long long &out);
bool validId(const std::string &text);
bool validPath(const std::string &text);
std::string extOf(const std::string &path);

// store
void storeInit(Store &store);
long long storeCount(const Store &store);
bool storeHas(const Store &store, const std::string &fid);
Record *storeGet(Store &store, const std::string &fid);
bool storeIsFull(const Store &store);
bool storeInsert(Store &store, const std::string &fid, long long size,
                 const std::string &path);
bool storeRestore(Store &store, const std::string &fid, long long size,
                  const std::string &path);
bool storeRemove(Store &store, const std::string &fid, Record &removed);
bool storeUpdateSize(Store &store, const std::string &fid, long long size,
                     long long &previous);
void storeSetCapacity(Store &store, long long capacity);
long long storeTotal(const Store &store);
std::vector<Record> storeAll(const Store &store);
std::vector<long long> storeSizes(const Store &store);

// history
void historyInit(History &hist);
long long historyDepth(const History &hist);
void historyRecord(History &hist, const std::string &action,
                   const std::string &fid, long long size,
                   const std::string &path);
bool historyCanUndo(const History &hist, long long steps);
Lines historyUndo(History &hist, Store &store, long long steps);

// mutations
Lines cmdAdd(Store &store, History &hist, const Lines &args);
Lines cmdUpdate(Store &store, History &hist, const Lines &args);
Lines cmdDel(Store &store, History &hist, const Lines &args);
Lines cmdCap(Store &store, History &hist, const Lines &args);
Lines cmdUndo(Store &store, History &hist, const Lines &args);

// query
Lines cmdGet(Store &store, const Lines &args);
Lines cmdList(Store &store, const Lines &args);
Lines cmdTop(Store &store, const Lines &args);

// ranking
bool recordLess(const Record &a, const Record &b);
std::vector<Record> sortRecords(std::vector<Record> input);
std::vector<Record> topK(const Store &store, long long k);
Lines topLines(const Store &store, long long k);
long long rankOf(const Store &store, const std::string &fid);

// analytics
long long medianSize(std::vector<long long> sizes);
Lines cmdStats(Store &store, const Lines &args);
std::map<std::string, std::pair<long long, long long>>
extTable(const Store &store);
std::vector<ExtRow> extRows(const Store &store);
Lines cmdExt(Store &store, const Lines &args);
std::string summary(const Store &store);

// main
Lines dispatchCommand(Store &store, History &hist, const Lines &tokens);
int runStream(std::istream &input, std::ostream &out);

#endif

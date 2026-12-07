#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

namespace dsx {

const int MAX_IDENT = 24;
const long long MAX_VALUE = 1000000000LL;
const long long MIN_VALUE = -1000000000LL;
const int MAX_DATASETS = 32;
const int MAX_ROWS = 2000;
const int MAX_HISTORY = 4096;

struct Record {
    int rid = 0;
    std::string name;
    std::string group;
    int value = 0;
};

struct Dataset {
    std::string name;
    std::vector<Record> records;
    int nextId = 1;

    explicit Dataset(const std::string &label) : name(label) {
    }
    std::size_t size() const {
        return records.size();
    }
};

class Store {
public:
    std::map<std::string, Dataset> datasets;
    std::vector<std::string> order;

    std::size_t count() const;
    Dataset *find(const std::string &name);
    Dataset *create(const std::string &name);
    int rowIndex(const Dataset &dataset, int rid) const;
    bool removeAt(Dataset &dataset, int index, Record &out);
    void insertAt(Dataset &dataset, const Record &record, int index);
    int allocate(Dataset &dataset);
};

struct Entry {
    std::string kind;
    std::string ds;
    int rid = 0;
    std::string field;
    std::string oldStr;
    int oldInt = 0;
    int pos = 0;
    int prevNextId = 0;
    Record record;
};

class History {
public:
    std::vector<Entry> entries;

    std::size_t size() const;
    void push(const Entry &entry);
    bool pop(Entry &out);
    void clear();
};

struct UndoResult {
    bool present = false;
    std::string field;
    int rid = 0;
};

struct Summary {
    long long count = 0;
    long long sum = 0;
    long long minimum = 0;
    long long maximum = 0;
    long long mean = 0;
    long long median = 0;
    long long mode = 0;
    long long range = 0;
};

bool isAlphaChar(char ch);
bool isDigitChar(char ch);
bool isIdent(const std::string &token);
bool parseInteger(const std::string &token, int &out);
bool parseUint(const std::string &token, int &out);
std::vector<std::string> tokenize(const std::string &line);
std::string commandOf(const std::vector<std::string> &tokens);

std::string doCreate(Store &store, const std::vector<std::string> &tokens);
std::string doAdd(Store &store, const std::vector<std::string> &tokens,
                  History &history);
std::string doUpdate(Store &store, const std::vector<std::string> &tokens,
                     History &history);
std::string doDelete(Store &store, const std::vector<std::string> &tokens,
                     History &history);

UndoResult undoOnce(Store &store, History &history);
std::string doUndo(Store &store, const std::vector<std::string> &tokens,
                   History &history);

std::vector<Record> matching(const Dataset &dataset, const std::string &group,
                             bool filtered);
std::string formatRow(const Record &record);
std::string doList(Store &store, const std::vector<std::string> &tokens);

std::string doRank(Store &store, const std::vector<std::string> &tokens);

long long truncDiv(long long numer, long long denom);
std::string formatScaled(long long units);
Summary computeSummary(const std::vector<int> &values);
std::string doSummary(Store &store, const std::vector<std::string> &tokens);
std::string doGroups(Store &store, const std::vector<std::string> &tokens);

}  // namespace dsx

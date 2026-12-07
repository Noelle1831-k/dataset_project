#pragma once

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <string>
#include <vector>
#include <algorithm>

const int MAX_COORD = 100;
const int MAX_NAME = 24;
const int MAX_DATASETS = 128;
const int MAX_POINTS = 512;
const int UNDO_LIMIT = 256;
const int BPS = 10000;
const int MAX_TOKENS = 8;

extern const char *ERR_SYNTAX;
extern const char *ERR_ARG;
extern const char *ERR_EXISTS;
extern const char *ERR_NO_DS;
extern const char *ERR_FULL;
extern const char *ERR_RANGE;
extern const char *ERR_SMALL;
extern const char *ERR_DEGENERATE;
extern const char *ERR_EMPTY;
extern const char *ERR_LIMIT;
extern const char *ERR_UNKNOWN;

struct Dataset {
    std::string id;
    std::string name;
    std::vector<int> xs;
    std::vector<int> ys;

    int size() const;
};

struct Store {
    std::vector<Dataset> items;

    int count() const;
    bool atLimit() const;
    Dataset *find(const std::string &dsId);
    void create(const std::string &dsId, const std::string &name);
    void drop(const std::string &dsId);
    std::vector<std::string> sortedIds() const;
};

struct UndoRec {
    std::string kind;
    std::string ds;
    int idx;
    int x;
    int y;
};

struct History {
    std::vector<UndoRec> stack;

    void push(const UndoRec &rec);
    bool pop(UndoRec &out);
};

extern const char *KIND_CREATE;
extern const char *KIND_ADD;
extern const char *KIND_DEL;

std::string applyUndo(Store &store, const UndoRec &rec);

std::vector<std::string> tokenize(const std::string &line);
bool parseNumber(const std::string &text, long long &out);
bool parseCoord(const std::string &text, int &out);
bool parsePositive(const std::string &text, int lo, int hi, int &out);
bool validName(const std::string &text);

long long isqrt(long long value);
bool pearsonBps(const Dataset &item, int &out);
bool spearmanBps(const Dataset &item, int &out);

std::string handleCreate(Store &store, History &hist,
                         const std::vector<std::string> &toks);
std::string handleAdd(Store &store, History &hist,
                      const std::vector<std::string> &toks);
std::string handleDel(Store &store, History &hist,
                      const std::vector<std::string> &toks);
std::string handleUndo(Store &store, History &hist,
                       const std::vector<std::string> &toks);
std::string handleRange(Store &store, const std::vector<std::string> &toks);
std::string handleList(Store &store, const std::vector<std::string> &toks);
std::string handleCorr(Store &store, const std::vector<std::string> &toks);
std::string handleStats(Store &store, const std::vector<std::string> &toks);
std::string handleTop(Store &store, const std::vector<std::string> &toks);

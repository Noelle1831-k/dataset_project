#pragma once

#include <algorithm>
#include <cctype>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

namespace artstudio {

constexpr int MAX_ASSETS = 128;
constexpr int MAX_HISTORY = 1024;
constexpr long long MAX_ID = 1000000;

struct Asset {
    int id;
    std::string kind;
    std::string name;
    int palette;
    int complexity;
    int layer;
    int score() const;
};

using Snapshot = std::map<int, Asset>;

struct Store {
    Snapshot items;
    int count() const;
    bool contains(int id) const;
    const Asset *get(int id) const;
    void insert(const Asset &asset);
    void remove(int id);
    Snapshot snapshot() const;
    void restore(const Snapshot &snapshot);
};

struct History {
    std::vector<Snapshot> snapshots;
    bool empty() const;
    size_t remaining() const;
    void push(const Snapshot &snapshot);
    bool pop(Snapshot &out);
};

struct AddArgs {
    long long id;
    std::string kind;
    std::string name;
    int palette;
    int complexity;
    int layer;
};

struct UpdateArgs {
    long long id;
    int palette;
    int complexity;
    int layer;
};

struct QueryArgs {
    std::string kind;
    int low;
    int high;
};

struct RankArgs {
    std::string kind;
    int limit;
};

bool parseIntStrict(const std::string &text, long long &value);
bool inRange(long long value, long long low, long long high);
std::string normalizeKind(const std::string &text);
bool validName(const std::string &text);
bool parseAdd(const std::vector<std::string> &args, AddArgs &out, std::string &error);
bool parseUpdate(const std::vector<std::string> &args, UpdateArgs &out, std::string &error);
bool parseQuery(const std::vector<std::string> &args, QueryArgs &out, std::string &error);
bool parseRank(const std::vector<std::string> &args, RankArgs &out, std::string &error);
bool parseUndo(const std::vector<std::string> &args, long long &count, std::string &error);

std::vector<std::string> addAsset(Store &store, History &history,
                                  const std::vector<std::string> &args);
std::vector<std::string> updateAsset(Store &store, History &history,
                                     const std::vector<std::string> &args);
std::vector<std::string> deleteAsset(Store &store, History &history,
                                     const std::vector<std::string> &args);
std::vector<std::string> undoCommands(Store &store, History &history,
                                      const std::vector<std::string> &args);

std::string assetLine(const Asset &asset);
bool matches(const Asset &asset, const std::string &kind, int low, int high);
std::vector<const Asset *> orderedMatches(const Store &store, const std::string &kind,
                                          int low, int high);
std::vector<std::string> queryAssets(Store &store, const std::vector<std::string> &args);

bool assetCompare(const Asset *left, const Asset *right);
std::vector<std::string> rankAssets(Store &store, const std::vector<std::string> &args);

int medianValue(const std::vector<int> &values);
const Asset *bestAsset(const std::vector<const Asset *> &assets);
std::vector<std::string> statsCommand(Store &store, const std::vector<std::string> &args);

}  // namespace artstudio

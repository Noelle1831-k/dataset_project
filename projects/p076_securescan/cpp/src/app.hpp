#ifndef SECURESCAN_APP_HPP
#define SECURESCAN_APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

constexpr long long MIN_ID = 1;
constexpr long long MAX_ID = 99999;
constexpr long long MAX_HASH = 1000000000;
constexpr long long MAX_RISK = 100;

struct Asset {
    int assetId;
    std::string name;
    std::string kind;
    long long risk;
    long long baselineHash;
    long long lastHash;
    long long verifyCount;
    long long drift;
    long long tampered;
    long long findings;
    long long threatPoints;
    long long maxSeverity;
};

struct Alert {
    int alertId;
    int assetId;
    std::string kind;
    long long severity;
    std::string detail;
};

struct Store {
    std::vector<Asset> assets;
    std::vector<Alert> alerts;
    int nextAlertId;
};

struct HistoryEntry {
    std::string action;
    int targetId;
    std::vector<Asset> assets;
    std::vector<Alert> alerts;
    int nextAlertId;
};

using History = std::vector<HistoryEntry>;

bool isSpaceChar(char value);
std::vector<std::string> splitLine(const std::string &line);
bool parseInteger(const std::string &text, long long low, long long high, long long &out);
bool validName(const std::string &token);
bool validKind(const std::string &token);
bool validCode(const std::string &token);

Store createStore();
Asset createAsset(int assetId, const std::string &name, const std::string &kind,
                  long long risk, long long baselineHash);
Asset *findAsset(Store &store, int assetId);
const Asset *findAsset(const Store &store, int assetId);
void storeAddAsset(Store &store, const Asset &asset);
bool storeRemoveAsset(Store &store, int assetId);
Alert storeAddAlert(Store &store, int assetId, const std::string &kind,
                    long long severity, const std::string &detail);
int assetCount(const Store &store);

void pushHistory(History &history, const Store &store,
                 const std::string &action, int targetId);
std::string undoCommand(History &history, Store &store);
bool canUndo(const History &history);
int historyDepth(const History &history);
const HistoryEntry *latestEntry(const History &history);
void clearHistory(History &history);

std::string mutationAdd(Store &store, History &history, const std::vector<std::string> &args);
std::string mutationScan(Store &store, History &history, const std::vector<std::string> &args);
std::string mutationVerify(Store &store, History &history, const std::vector<std::string> &args);
std::string mutationUpdate(Store &store, History &history, const std::vector<std::string> &args);
std::string mutationDelete(Store &store, History &history, const std::vector<std::string> &args);

std::vector<std::string> reportRange(const Store &store, const std::vector<std::string> &args);
std::vector<int> matchingIds(const Store &store, const std::string &kind,
                             long long minimum, long long maximum);

long long scoreOf(const Asset &asset);
std::vector<std::string> reportStats(const Store &store, const std::vector<std::string> &args);
std::vector<std::string> reportAlerts(const Store &store, const std::vector<std::string> &args);
std::map<int, long long> assetScoreMap(const Store &store);

std::vector<const Asset *> rankedAssets(const Store &store, long long limit);
std::vector<std::string> reportTop(const Store &store, const std::vector<std::string> &args);
int bestAssetId(const Store &store);

std::vector<std::string> dispatch(const std::vector<std::string> &tokens, Store &store, History &history);
void runEngine(std::istream &input, std::ostream &output);

#endif

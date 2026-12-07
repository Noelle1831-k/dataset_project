#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cctype>
#include <cerrno>
#include <climits>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

const int MAX_WEIGHT = 10000;
const int MAX_ID_LEN = 32;
const int MAX_LABEL_LEN = 16;
const int MAX_TAGS = 8;
const int MAX_HISTORY = 40;

struct Asset {
    std::string asset_id;
    std::string category;
    int weight;
    std::vector<std::string> tags;

    Asset();
    Asset(const std::string &id, const std::string &group, int score,
          const std::vector<std::string> &labels);
    Asset Clone() const;
};

struct Store {
    std::map<std::string, Asset> assets;

    int Count() const;
    bool Has(const std::string &asset_id) const;
    Asset *Get(const std::string &asset_id);
    bool Insert(const Asset &asset);
    bool Remove(const std::string &asset_id);
    std::vector<Asset> Ordered() const;
    std::vector<Asset> Snapshot() const;
    void Restore(const std::vector<Asset> &records);
};

struct AssetFields {
    bool ok;
    std::string error;
    std::string asset_id;
    std::string category;
    int weight;
    std::vector<std::string> tags;

    AssetFields();
};

struct MutationResult {
    bool ok;
    std::string message;

    MutationResult(bool success, const std::string &text);
};

struct StatsReport {
    int count;
    int total;
    int mean;
    int minimum;
    int maximum;
    std::map<std::string, int> tags;

    StatsReport();
};

using HistoryStack = std::vector<std::vector<Asset>>;

std::vector<std::string> Tokenize(const std::string &line);
bool ParseInteger(const std::string &token, long long &value);
bool ValidIdentifier(const std::string &token, int limit);
bool ParseTags(const std::string &raw, std::vector<std::string> &tags,
               std::string &error);
AssetFields ParseAssetFields(const std::vector<std::string> &tokens,
                             int weight_index);

MutationResult AddAsset(Store &store, const std::string &asset_id,
                        const std::string &category, int weight,
                        const std::vector<std::string> &tags);
MutationResult UpdateAsset(Store &store, const std::string &asset_id,
                           const std::string &category, int weight,
                           const std::vector<std::string> &tags);
MutationResult AttachTag(Store &store, const std::string &asset_id,
                         const std::string &tag);
MutationResult RemoveAsset(Store &store, const std::string &asset_id);

std::vector<Asset> Capture(const Store &store);
int Push(HistoryStack &stack, const std::vector<Asset> &snapshot);
bool CanUndo(const HistoryStack &stack);
MutationResult Undo(Store &store, HistoryStack &stack);

bool Matches(const Asset &asset, const std::string &category,
             const std::string &tag);
std::vector<Asset> FilterAssets(const Store &store,
                                const std::string &category,
                                const std::string &tag);

bool CompareAssets(const Asset &left, const Asset &right);
std::vector<Asset> SortAssets(std::vector<Asset> assets);
std::vector<Asset> RankAssets(const Store &store, int limit,
                              const std::string &tag);
std::vector<std::string> RankLines(const Store &store, int limit,
                                   const std::string &tag);

StatsReport Summarize(const Store &store, const std::string &category);
std::vector<std::string> StatsLines(const Store &store,
                                    const std::string &category);

std::string ToUpper(std::string text);
std::vector<std::string> ListLines(const Store &store,
                                   const std::string &category,
                                   const std::string &tag);
std::string Execute(Store &store, HistoryStack &stack,
                    const std::string &line);
int Main();

#endif

#pragma once
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <map>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;
constexpr int kScale = 10000;
constexpr int kTokenMax = 16;
constexpr int kMaxTokens = 24;

enum class Status { Ok = 0, BadArg, NotFound, Exists, Range, Unknown };

struct Dataset {
    std::string name;
    std::vector<std::string> tokens;
};

struct Registry {
    std::unordered_map<std::string, Dataset> records;
    bool Add(const Dataset& dataset);
    bool Update(const Dataset& dataset);
    bool Remove(const std::string& name);
    const Dataset* Find(const std::string& name) const;
    std::vector<std::string> Ids() const;
    int Count() const;
    std::map<std::string, std::vector<std::string>> Export() const;
    void Restore(const std::map<std::string, std::vector<std::string>>& state);
};

struct Snapshot {
    std::string action;
    std::map<std::string, std::vector<std::string>> state;
};

struct Journal {
    std::vector<Snapshot> snapshots;
    Journal();
    void Record(const std::string& action,
                const std::map<std::string, std::vector<std::string>>& state);
    int Version() const;
    Status Rollback(int steps,
                    std::map<std::string, std::vector<std::string>>& restored,
                    int& version);
};

struct Result {
    Status status;
    std::string line;
};

struct ScoreRow {
    std::string name;
    i64 score;
};

struct MatrixRow {
    std::string name;
    std::vector<i64> scores;
};

struct Summary {
    int count;
    i64 mean;
    i64 median;
    i64 p90;
    int outliers;
};

struct OperationEngine {
    Registry registry;
    Journal journal;
    OperationEngine();
    Result Register(const std::string& name, const std::vector<std::string>& raw);
    Result Update(const std::string& name, const std::vector<std::string>& raw);
    Result Remove(const std::string& name);
    Result Rollback(int steps);
};

std::string StatusCode(Status status);
std::vector<std::string> Split(const std::string& line);
bool ParseUInt(const std::string& text, i64 low, i64 high, i64& value);
bool ValidName(const std::string& text, int limit);
std::string CommandName(const std::string& token);
std::string NormalizeMetric(const std::string& text);
bool NormalizeTokens(const std::vector<std::string>& raw, std::vector<std::string>& clean);
bool BuildDataset(const std::string& name, const std::vector<std::string>& raw, Dataset& out);
i64 IntersectionSize(const Dataset& left, const Dataset& right);
int DatasetSize(const Dataset& dataset);
std::string TokenCsv(const Dataset& dataset);
i64 Jaccard(const Dataset& left, const Dataset& right);
i64 Cosine(const Dataset& left, const Dataset& right);
i64 Similarity(const Dataset& left, const Dataset& right, const std::string& metric);
Summary Summarize(const std::vector<i64>& scores);
Status Compare(const Registry& registry, const std::string& left,
               const std::string& right, const std::string& metric, i64& score);
Status RankedRows(const Registry& registry, const std::string& target,
                  const std::string& metric, i64 low, i64 high, int limit,
                  std::vector<ScoreRow>& rows);
void BuildMatrix(const Registry& registry, const std::string& metric,
                 std::vector<std::string>& ids, std::vector<MatrixRow>& rows);
}

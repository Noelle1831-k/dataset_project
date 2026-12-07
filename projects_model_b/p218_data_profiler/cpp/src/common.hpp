#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <deque>
#include <map>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace engine {

using i64 = long long;
using Params = std::map<std::string, std::string>;

inline constexpr i64 MIN_INT = -1000000000LL;
inline constexpr i64 MAX_INT = 1000000000LL;
inline constexpr i64 MAX_SAMPLES = 20000;
inline constexpr const char *DEFAULT_GROUP = "default";

enum class Status { Ok, BadArg, NotFound, Empty, Limit, Exists, NoHistory, Unknown };

class ProtocolError : public std::runtime_error {
public:
    explicit ProtocolError(const std::string &code) : std::runtime_error(code), code_(code) {}
    const std::string &code() const { return code_; }
private:
    std::string code_;
};

struct Dataset {
    std::string ident;
    std::string name;
    std::string group;
    std::vector<std::optional<i64>> values;
    Dataset clone() const;
};

struct ParsedLine {
    std::string command;
    Params params;
};

class Registry {
public:
    bool add(const Dataset &dataset);
    Dataset *get(const std::string &ident);
    const Dataset *get(const std::string &ident) const;
    bool remove(const std::string &ident);
    std::vector<Dataset *> allSorted();
    std::vector<const Dataset *> allSorted() const;
    std::size_t size() const;
    i64 totalSamples() const;
    i64 missingSamples() const;
    std::map<std::string, Dataset> snapshot() const;
    void restore(const std::map<std::string, Dataset> &state);
private:
    std::map<std::string, Dataset> items_;
};

struct JournalEntry {
    std::string label;
    std::map<std::string, Dataset> state;
};

class Journal {
public:
    explicit Journal(std::size_t limit = 2500);
    void record(const std::string &label, const Registry &registry);
    i64 undo(i64 steps, Registry &registry);
    std::size_t depth() const;
    std::string latestLabel() const;
private:
    std::deque<JournalEntry> entries_;
    std::size_t limit_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, Journal &journal);
    std::string registerDataset(const Params &params);
    std::string updateDataset(const Params &params);
    std::string removeDataset(const Params &params);
    std::string rollback(const Params &params);
private:
    Registry &registry_;
    Journal &journal_;
};

struct Stats {
    i64 count = 0;
    i64 present = 0;
    i64 missing = 0;
    i64 missingBp = 0;
    i64 meanX100 = 0;
    i64 medianX100 = 0;
    i64 minimum = 0;
    i64 maximum = 0;
    i64 range = 0;
    i64 outliers = 0;
};

ParsedLine tokenizeLine(const std::string &line);
i64 decodeInt64(const std::string &text, const std::string &name, i64 minimum = MIN_INT, i64 maximum = MAX_INT);
std::optional<i64> decodeValue(const std::string &text);
void requireKeys(const Params &params, std::initializer_list<const char *> keys);
void rejectUnknown(const Params &params, std::initializer_list<const char *> allowed);
std::string decodeId(const std::string &text);
std::string decodeLabel(const std::string &text);
std::string upperText(std::string text);
std::string statusCode(Status status);

Dataset buildDataset(const std::string &ident, const std::string &name, const std::string &group);
Status applyAppend(Dataset &dataset, std::optional<i64> value);
Status applyReplace(Dataset &dataset, i64 index, std::optional<i64> value);
std::vector<i64> presentValues(const Dataset &dataset);
bool metricIsValid(const std::string &metric);

Stats summarize(const Dataset &dataset, i64 band = 0);
i64 metricValue(const Stats &stats, const std::string &metric);
std::string formatProfile(const Dataset &dataset, i64 band);

std::vector<std::string> filterDatasets(Registry &registry, const Params &params);
std::vector<std::string> rankDatasets(Registry &registry, const Params &params);

} // namespace engine

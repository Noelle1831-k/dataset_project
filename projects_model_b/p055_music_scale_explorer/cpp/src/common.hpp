#ifndef P055_COMMON_HPP
#define P055_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <limits>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status {
    Ok = 0,
    BadArg,
    BadRange,
    NotFound,
    Exists,
    Full,
    Empty,
    BadCommand,
    Internal
};

inline const char *statusCode(Status status) {
    switch (status) {
    case Status::Ok:
        return "OK";
    case Status::BadArg:
        return "ARG";
    case Status::BadRange:
        return "RANGE";
    case Status::NotFound:
        return "NOT_FOUND";
    case Status::Exists:
        return "EXISTS";
    case Status::Full:
        return "FULL";
    case Status::Empty:
        return "EMPTY";
    case Status::BadCommand:
        return "CMD";
    default:
        return "INTERNAL";
    }
}

struct ParseFailure {
    Status status;
};

[[noreturn]] inline void fail(Status status) {
    throw ParseFailure{status};
}

struct ScaleState {
    std::string id;
    std::string name;
    int root = 0;
    int rating = 0;
    std::vector<int> steps;
};

struct RegistryState {
    i64 revision = 0;
    std::vector<ScaleState> scales;
};

struct Scale {
    std::string id;
    std::string name;
    int root = 0;
    int rating = 0;
    std::vector<int> steps;

    std::vector<int> pitchClasses() const;
    int uniqueCount() const;
    int span() const;
    int degrees() const;
    std::string patternText() const;
    std::string pitchesText() const;
    ScaleState toState() const;

    static Scale fromState(const ScaleState &state);
};

struct ScalePatch {
    bool hasName = false;
    std::string name;
    bool hasRoot = false;
    int root = 0;
    bool hasPattern = false;
    std::vector<int> steps;
    bool hasRating = false;
    int rating = 0;
};

Scale buildScale(const std::string &id, const std::string &name, int root,
                 int rating, const std::vector<int> &steps);
Scale changedScale(const Scale &scale, const ScalePatch &patch);

class Registry {
  public:
    i64 revision = 0;
    bool add(const Scale &scale, Status &status);
    bool replace(const Scale &scale, Status &status);
    bool remove(const std::string &scale_id, Status &status);
    const Scale *get(const std::string &scale_id) const;
    std::vector<Scale> allScales() const;
    std::size_t count() const;
    RegistryState exportState() const;
    void loadState(const RegistryState &state);

  private:
    std::unordered_map<std::string, Scale> items_;
};

class Journal {
  public:
    explicit Journal(const Registry &registry);
    void capture(const Registry &registry);
    std::size_t history() const;
    bool rollback(Registry &registry, int steps, Status &status);

  private:
    std::vector<RegistryState> snapshots_;
};

struct SearchCriteria {
    bool has_root = false;
    int root = 0;
    int min_deg = 0;
    int max_deg = 12;
    int min_rating = 0;
    int max_rating = 1000;
};

struct FilterResult {
    std::size_t matched = 0;
    std::vector<Scale> rows;
};

struct ReportValues {
    i64 count = 0;
    i64 total_rating = 0;
    i64 avg_bp = 0;
    i64 median = 0;
    i64 p90 = 0;
    std::string top = "-";
    i64 unique_min = 0;
    i64 unique_max = 0;
};

std::vector<std::string> tokenize(const std::string &line);
i64 parseInt(const std::string &raw, i64 low, i64 high);
std::string parseId(const std::string &raw);
std::string parseName(const std::string &raw);
std::vector<int> parsePattern(const std::string &raw);
std::string parseEnum(const std::string &raw,
                      const std::vector<std::string> &allowed);
int parseFlag(const std::string &raw);
std::unordered_map<std::string, std::string>
parseFields(const std::vector<std::string> &tokens,
            const std::vector<std::string> &allowed);
void requireFields(const std::unordered_map<std::string, std::string> &fields,
                   const std::vector<std::string> &names);

const std::vector<std::string> &sortFields();
FilterResult filterScales(const Registry &registry, const SearchCriteria &criteria,
                          const std::string &sort_field, bool descending,
                          int limit);
const Scale *topScale(const std::vector<Scale> &scales);

i64 averageBasisPoints(i64 total, i64 count);
i64 percentile(const std::vector<int> &values, int percent);
ReportValues evaluateMetrics(const std::vector<Scale> &scales);
std::string renderReport(const ReportValues &values);
std::string renderFilterRow(const Scale &scale);
std::string renderScale(const Scale &scale);

struct CommandOutput {
    Status status = Status::Ok;
    std::vector<std::string> lines;
};

class OperationEngine {
  public:
    OperationEngine();
    CommandOutput execute(const std::string &command,
                          const std::vector<std::string> &tokens);

  private:
    void commit();
    std::vector<std::string> applyDefine(const std::vector<std::string> &tokens);
    std::vector<std::string> applyUpdate(const std::vector<std::string> &tokens);
    std::vector<std::string> applyRemove(const std::vector<std::string> &tokens);
    std::vector<std::string> applyInspect(const std::vector<std::string> &tokens);
    std::vector<std::string> applyFilter(const std::vector<std::string> &tokens);
    std::vector<std::string> applyReport(const std::vector<std::string> &tokens);
    std::vector<std::string> applyRollback(const std::vector<std::string> &tokens);

    Registry registry_;
    Journal journal_;
};

} // namespace engine

#endif

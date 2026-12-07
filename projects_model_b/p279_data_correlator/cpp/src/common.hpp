#ifndef DATA_CORRELATOR_COMMON_HPP
#define DATA_CORRELATOR_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <deque>
#include <map>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

struct ProtocolError {
    std::string code;
    explicit ProtocolError(const std::string &value) : code(value) {}
};

struct ParsedCommand {
    std::string verb;
    std::unordered_map<std::string, std::string> args;
};

struct Series {
    std::string ident;
    std::string name;
    std::string group;
    std::vector<i64> samples;
};

struct Snapshot {
    i64 revision = 0;
    std::vector<Series> items;
};

struct SampleStats {
    i64 n = 0;
    i64 sum = 0;
    i64 min_value = 0;
    i64 max_value = 0;
    i64 mean_bp = 0;
    i64 median_bp = 0;
    i64 p25_bp = 0;
    i64 p75_bp = 0;
};

struct RankRow {
    std::string ident;
    i64 coeff = 0;
};

struct RankResult {
    Status status = Status::Ok;
    std::vector<RankRow> rows;
};

ParsedCommand tokenize(const std::string &line);
i64 decodeInt(const std::string &text, i64 low, i64 high);
std::string decodeId(const std::string &text);
std::string decodeName(const std::string &text);
std::string decodeGroup(const std::string &text);
std::string decodeMethod(const std::string &text);
bool hasArg(const ParsedCommand &command, const std::string &key);
std::string requireArg(const ParsedCommand &command, const std::string &key);
void rejectUnknown(const ParsedCommand &command,
                   const std::vector<std::string> &allowed);
i64 optionalInt(const ParsedCommand &command, const std::string &key,
                i64 fallback, i64 low, i64 high);

Series buildSeries(const std::string &ident, const std::string &name,
                   const std::string &group);
Series cloneSeries(const Series &series);
void appendSample(Series &series, i64 value);
void replaceSample(Series &series, std::size_t index, i64 value);
bool isEligiblePair(const Series &left, const Series &right);
std::string classifyStrength(i64 basis_points);
std::string coefficientDirection(i64 basis_points);
std::vector<Series> snapshotPayload(const std::vector<Series> &series_list);

i64 roundDiv(i64 numerator, i64 denominator);
i64 pearsonBasis(const std::vector<i64> &left, const std::vector<i64> &right);
std::vector<i64> midRanks(const std::vector<i64> &values);
i64 spearmanBasis(const std::vector<i64> &left, const std::vector<i64> &right);
i64 correlateBasis(const std::vector<i64> &left, const std::vector<i64> &right,
                   const std::string &method);
SampleStats describeSamples(const std::vector<i64> &values);
std::string formatCorrelation(const Series &left, const Series &right,
                              const std::string &method, i64 coeff);
std::string formatRankRow(i64 position, const std::string &ident, i64 coeff);
std::string formatReport(const Series &series);
std::vector<std::string> renderRankings(const Series &anchor,
                                        const std::string &method,
                                        const std::vector<RankRow> &rows);

class Repository {
public:
    i64 count() const;
    bool contains(const std::string &ident) const;
    Series *find(const std::string &ident);
    const Series *find(const std::string &ident) const;
    void add(const Series &series);
    void remove(const std::string &ident);
    void commit();
    std::vector<Series> all() const;
    std::vector<std::string> ids() const;
    Snapshot snapshot() const;
    void restore(const Snapshot &payload);
    i64 revision() const;
private:
    std::vector<Series> items_;
    i64 revision_ = 0;
};

class Journal {
public:
    explicit Journal(std::size_t capacity = 128);
    std::size_t depth() const;
    bool empty() const;
    void record(const Snapshot &payload);
    i64 undo(Repository &repository, i64 limit);
    std::string summary() const;
private:
    std::deque<Snapshot> frames_;
    std::size_t capacity_;
};

class OperationEngine {
public:
    OperationEngine(Repository &repository, Journal &journal);
    std::string registerSeries(const std::string &ident, const std::string &name,
                               const std::string &group);
    std::string appendValue(const std::string &ident, i64 value);
    std::string updateValue(const std::string &ident, i64 index, i64 value);
    std::string removeSeries(const std::string &ident);
    std::string rollback(i64 requested);
    Series *find(const std::string &ident);
    const Series *find(const std::string &ident) const;
    std::vector<Series> all() const;
    i64 revision() const;
    std::size_t historyDepth() const;
private:
    Repository &repository_;
    Journal &journal_;
};

RankResult rankCandidates(const OperationEngine &engine,
                          const Series &anchor, const std::string &method,
                          i64 limit, const std::string *group);

}  // namespace engine

#endif

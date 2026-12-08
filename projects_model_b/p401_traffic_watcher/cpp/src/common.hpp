#ifndef TRAFFIC_WATCHER_COMMON_HPP
#define TRAFFIC_WATCHER_COMMON_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status {
    Ok,
    BadArg,
    NotFound,
    Empty,
    Duplicate,
    Range,
    Syntax
};

struct ProtocolError {
    Status code;
    explicit ProtocolError(Status value) : code(value) {}
};

std::string statusText(Status code);

struct Segment {
    std::string id;
    std::string name;
    i64 speed = 0;
    i64 flow = 0;
    i64 occ = 0;
    i64 score = 0;
    std::string status;
};

struct ParsedLine {
    bool blank = false;
    std::string verb;
    std::map<std::string, std::string> params;
};

bool parseLine(const std::string &text, ParsedLine &parsed);
std::string upperAscii(const std::string &text);
std::string lowerAscii(const std::string &text);
void ensureKeys(const std::map<std::string, std::string> &params,
                const std::set<std::string> &allowed);
i64 decodeInt(const std::map<std::string, std::string> &params,
              const std::string &key, i64 fallback, bool required,
              i64 low, i64 high);
std::string decodeId(const std::map<std::string, std::string> &params,
                     const std::string &key);
std::string decodeName(const std::map<std::string, std::string> &params);

bool isStatus(const std::string &value);
i64 scoreFor(i64 speed, i64 flow, i64 occ);
std::string classify(i64 score);
Segment buildSegment(const std::string &segmentId, const std::string &name,
                     i64 speed, i64 flow, i64 occ);
Segment withObservation(const Segment &segment, i64 speed, i64 flow, i64 occ);

class Registry {
public:
    void add(const Segment &segment);
    const Segment *get(const std::string &segmentId) const;
    Segment remove(const std::string &segmentId);
    void restore(const Segment &segment);
    std::vector<Segment> allSegments() const;
    std::size_t count() const;
    std::map<std::string, std::size_t> statusCounts() const;
    bool empty() const;

private:
    std::unordered_map<std::string, Segment> items_;
};

struct Change {
    std::string kind;
    Segment before;
};

class Journal {
public:
    void record(const std::string &kind, const Segment &before);
    std::size_t depth() const;
    std::vector<Change> takeLast(i64 steps);
    std::pair<std::size_t, std::size_t> replay(Registry &registry, i64 steps);

private:
    std::vector<Change> entries_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, Journal &journal);
    std::vector<std::string> registerSegment(
        const std::map<std::string, std::string> &params);
    std::vector<std::string> updateSegment(
        const std::map<std::string, std::string> &params);
    std::vector<std::string> removeSegment(
        const std::map<std::string, std::string> &params);
    std::vector<std::string> rollback(
        const std::map<std::string, std::string> &params);

private:
    Registry &registry_;
    Journal &journal_;
};

std::vector<Segment> orderedSegments(std::vector<Segment> segments);
std::vector<std::string> filterSegments(
    const Registry &registry, const std::map<std::string, std::string> &params);
std::vector<std::string> leaderboard(
    const Registry &registry, const std::map<std::string, std::string> &params);

i64 floorMean(const std::vector<i64> &values);
i64 lowerMedian(const std::vector<i64> &values);
i64 nearestRank(const std::vector<i64> &values, i64 percent);
std::string actionLine(const std::string &verb, const Segment &segment);
std::string reportEntityLine(const Segment &segment);
std::string aggregateLine(const std::vector<Segment> &segments,
                          const std::map<std::string, std::size_t> &counts,
                          const std::string &topId);
std::string filterHeader(std::size_t total);
std::string filterRow(const Segment &segment);
std::string leaderboardHeader(std::size_t total);
std::string leaderboardRow(std::size_t rank, const Segment &segment);

}  // namespace engine

#endif

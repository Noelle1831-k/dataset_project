#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
using Pairs = std::map<std::string, std::string>;
using Lines = std::vector<std::string>;

enum class Status { Ok, BadArg, NotFound, Empty };
enum class Severity { Critical, High, Medium, Low };

struct LexError {
    std::string code;
    explicit LexError(std::string value) : code(std::move(value)) {}
};

Lines splitTokens(const std::string &line);
Pairs parsePairs(const Lines &tokens);
void requireKeys(const Pairs &pairs, const Lines &required, const Lines &optional = Lines());
i64 parseDecimal(const std::string &value, i64 low, i64 high);
std::string validateId(const std::string &value);
std::string validateIp(const std::string &value);
std::string validateProto(const std::string &value);
i64 validatePort(const std::string &value);
i64 validateBytes(const std::string &value);

struct Flow {
    std::string id;
    std::string src;
    std::string dst;
    std::string proto;
    i64 bytes = 0;
    i64 port = 0;
    i64 score = 0;
    Severity severity = Severity::Low;
    int alert = 0;
};

i64 scoreFlow(const std::string &proto, i64 bytes, i64 port);
Severity severityFor(i64 score);
std::string severityName(Severity level);
int alertFor(i64 score);
int severityIndex(Severity level);
Flow createFlow(const std::string &id, const std::string &src, const std::string &dst,
                const std::string &proto, i64 bytes, i64 port);
Flow rescoreFlow(const Flow &flow, i64 bytes);
Flow cloneFlow(const Flow &flow);

struct SnapshotFrame {
    std::string id;
    Flow flow;
};
using Snapshot = std::vector<SnapshotFrame>;

struct Registry {
    std::unordered_map<std::string, Flow> index;
    Lines order;
    i64 bytesSeen = 0;

    const Flow *find(const std::string &id) const;
    Flow *findMutable(const std::string &id);
    bool add(const Flow &flow);
    bool replace(const Flow &flow);
    bool remove(const std::string &id);
    Lines ids() const;
    std::vector<Flow> allFlows() const;
    std::size_t count() const;
    int alerts() const;
    Snapshot snapshot() const;
    void restore(const Snapshot &frames);
};

struct JournalEntry {
    std::string action;
    std::string id;
    Snapshot frames;
};

struct Journal {
    std::vector<JournalEntry> entries;
    std::size_t depth() const;
    bool isEmpty() const;
    void record(const std::string &action, const std::string &id, const Snapshot &snapshot);
    Status pop(JournalEntry &out);
};

struct FilterQuery {
    bool hasProto = false;
    std::string proto;
    i64 minScore = 0;
    i64 maxScore = 10000;
    std::string sortKey = "score";
    std::string order = "desc";
    bool hasLimit = false;
    i64 limit = 0;
};

FilterQuery parseFilter(const Pairs &pairs);
bool matches(const Flow &flow, const FilterQuery &query);
std::vector<Flow> sortFlows(std::vector<Flow> flows, const std::string &sortKey,
                            const std::string &order);
std::vector<Flow> applyFilter(const std::vector<Flow> &flows, const FilterQuery &query);
std::vector<Flow> leaderboard(const std::vector<Flow> &flows, i64 limit);

struct Stats {
    i64 flows = 0;
    i64 alerts = 0;
    i64 bytesTotal = 0;
    i64 bytesMean = 0;
    i64 bytesMedian = 0;
    i64 bytesP95 = 0;
    i64 severity[4] = {0, 0, 0, 0};
    i64 protos[3] = {0, 0, 0};
};

i64 medianBytes(const std::vector<i64> &sortedValues);
i64 percentile(const std::vector<i64> &sortedValues, int rankPercent);
Stats computeStats(const std::vector<Flow> &flows);
std::string renderFlow(const Flow &flow);
std::string renderRank(int position, const Flow &flow);
std::string renderReport(const Stats &stats);
std::string renderAck(const std::string &action, const Flow &flow);

class OperationEngine {
public:
    Registry registry;
    Journal journal;
    Lines registerFlow(const Pairs &pairs);
    Lines updateFlow(const Pairs &pairs);
    Lines removeFlow(const Pairs &pairs);
    Lines rollbackFlow(const Pairs &pairs);
};

}  // namespace engine

#endif

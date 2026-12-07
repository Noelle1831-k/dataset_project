#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <map>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status {
    Ok = 0,
    Syntax,
    Arg,
    Range,
    Dup,
    NotFound,
    Empty,
    Policy,
    BadState,
    Unknown,
};

struct EngineError {
    Status code;
    explicit EngineError(Status value) : code(value) {}
};

inline const std::string STATUS_OPEN = "OPEN";
inline const std::string STATUS_REVIEW = "REVIEW";
inline const std::string STATUS_MERGED = "MERGED";

constexpr i64 MIN_LINES = 0;
constexpr i64 MAX_LINES = 200000;
constexpr i64 MIN_PRIORITY = 1;
constexpr i64 MAX_PRIORITY = 5;
constexpr i64 MAX_CONFLICTS = 1000;
constexpr i64 MAX_TOP = 200;
constexpr i64 MAX_STEPS = 20000;

struct Workspace {
    std::string eid;
    std::string owner;
    i64 lines = 0;
    i64 priority = 0;
    i64 reviewed = 0;
    i64 conflicts = 0;
    i64 rev = 1;
    std::string status = STATUS_OPEN;
};

struct Registry {
    std::map<std::string, Workspace> items;

    bool has(const std::string& eid) const;
    const Workspace& get(const std::string& eid) const;
    void add(const Workspace& workspace);
    void put(const Workspace& workspace);
    void remove(const std::string& eid);
    std::vector<Workspace> all() const;
    size_t count() const;
    i64 totalLines() const;
    std::vector<std::pair<std::string, i64>> statusCounts() const;
};

struct JournalEntry {
    std::string op;
    std::string eid;
    bool hasPrev = false;
    Workspace prev;
};

struct Journal {
    std::deque<JournalEntry> entries;

    void record(const std::string& op, const std::string& eid, const Workspace* prev);
    bool pop(JournalEntry& out);
    size_t size() const;
    std::string lastOp() const;
    void clear();
};

struct OperationEngine {
    Registry registry;
    Journal journal;

    const Workspace& lookup(const std::string& eid) const;
    Workspace create(const std::string& eid, const std::string& owner, i64 lines, i64 priority);
    Workspace review(const std::string& eid, i64 amount);
    Workspace conflict(const std::string& eid, i64 delta);
    Workspace merge(const std::string& eid);
    i64 rollback(i64 steps);
};

std::vector<std::string> tokenize(const std::string& line);
std::string commandOf(const std::vector<std::string>& tokens);
std::map<std::string, std::string> parsePairs(const std::vector<std::string>& tokens,
                                              const std::vector<std::string>& allowed);
i64 parseInteger(const std::string& raw, i64 minimum, i64 maximum);
std::string parseIdent(const std::string& raw, size_t maxLength = 16);
std::string statusName(Status code);

Workspace buildWorkspace(const std::string& eid, const std::string& owner, i64 lines, i64 priority);
i64 coverageBp(const Workspace& workspace);
Workspace applyReview(const Workspace& workspace, i64 amount);
Workspace applyConflict(const Workspace& workspace, i64 delta);
bool mergeable(const Workspace& workspace);

i64 computeScore(const Workspace& workspace);
i64 meanScore(const std::vector<Workspace>& items);
i64 medianLines(const std::vector<Workspace>& items);
i64 percentileScore(const std::vector<Workspace>& items, i64 percent);
std::string formatDetail(const Workspace& workspace);
std::string formatResult(const std::vector<Workspace>& items);
std::string formatRow(size_t rank, const Workspace& workspace);

bool resolveStatus(const std::string& raw, std::string& out);
std::vector<std::string> runFilter(const Registry& registry, i64 minScore,
                                   const std::string& statusFilter, i64 limit);

}  // namespace engine

#endif

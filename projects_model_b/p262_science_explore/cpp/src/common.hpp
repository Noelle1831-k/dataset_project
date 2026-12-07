#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <limits>
#include <map>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty, Duplicate };

constexpr i64 kCalibrationHigh = 10000;
constexpr i64 kTrialLow = -1000;
constexpr i64 kTrialHigh = 1000;
constexpr std::size_t kMaxTrials = 12;
constexpr std::size_t kRankLimit = 20;
constexpr i64 kAlertThreshold = 7000;
constexpr i64 kEliteThreshold = 8000;

struct Session {
    std::string sid;
    std::string domain;
    std::string instrument;
    i64 calibration = 0;
    std::vector<i64> trials;
};

struct CommandError {
    std::string code;
};

struct Lexer {
    static std::vector<std::string> splitLine(const std::string& raw);
    static i64 decodeInt(const std::string& token, i64 low, i64 high,
                         const std::string& code);
    static std::string decodeId(const std::string& token);
    static std::string decodeKeyword(const std::string& token,
                                     const std::vector<std::string>& allowed,
                                     const std::string& code);
    static void expectArity(const std::vector<std::string>& tokens,
                            std::size_t count);
};

struct DomainRules {
    static const std::vector<std::string>& domains();
    static const std::vector<std::string>& instruments();
    static bool isDomain(const std::string& value);
    static bool isInstrument(const std::string& value);
    static bool allows(const std::string& domain, const std::string& instrument);
    static Session buildSession(const std::string& sid, const std::string& domain,
                                const std::string& instrument, i64 calibration);
    static void checkTrial(i64 value, std::size_t count);
    static i64 medianOf(const Session& session);
    static i64 spreadOf(const Session& session);
    static i64 outliersOf(const Session& session);
    static i64 densityBonus(std::size_t trialCount);
    static std::string classOf(const Session& session, i64 score);
};

class Registry {
public:
    Status add(const Session& session);
    const Session* find(const std::string& sid) const;
    Session* findMutable(const std::string& sid);
    Status remove(const std::string& sid);
    std::vector<Session> sessions() const;
    std::size_t sessionCount() const;
    i64 totalTrials() const;
    i64 totalOutliers() const;
    std::map<std::string, i64> countsByDomain() const;
    std::vector<Session> snapshot() const;
    void restore(const std::vector<Session>& frozen);

private:
    std::vector<Session> items_;
};

struct JournalEntry {
    i64 seq = 0;
    std::string action;
    std::string sid;
    std::vector<Session> snapshot;
};

struct RollbackOutcome {
    std::size_t applied = 0;
    bool restored = false;
    std::vector<Session> state;
};

class Journal {
public:
    explicit Journal(std::size_t limit = 256);
    i64 record(const std::string& action, const std::string& sid,
               const std::vector<Session>& snapshot);
    std::size_t depth() const;
    std::string lastAction() const;
    const JournalEntry* peek(std::size_t back) const;
    RollbackOutcome rollback(std::size_t steps);
    void clear();

private:
    std::deque<JournalEntry> entries_;
    std::size_t limit_;
    i64 sequence_ = 0;
};

class OperationEngine {
public:
    OperationEngine(Registry& registry, Journal& journal);
    std::vector<std::string> registerSession(const std::string& sid,
                                             const std::string& domain,
                                             const std::string& instrument,
                                             i64 calibration);
    std::vector<std::string> measure(const std::string& sid, i64 value);
    std::vector<std::string> amend(const std::string& sid, i64 index, i64 value);
    std::vector<std::string> discard(const std::string& sid);
    std::vector<std::string> rollback(i64 steps);

private:
    void commit(const std::string& action, const std::string& sid,
                const std::vector<Session>& state);

    Registry& registry_;
    Journal& journal_;
};

struct ScoreStats {
    i64 sessions = 0;
    i64 trials = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 outliers = 0;
};

struct Metrics {
    static i64 stabilityScore(const Session& session);
    static i64 activityScore(const Session& session);
    static i64 scoreSession(const Session& session);
    static std::string classOf(const Session& session);
    static i64 percentileIndex(i64 count, i64 percent);
    static ScoreStats rollup(const Registry& registry);
    static std::string formatScanRow(const Session& session);
    static std::string formatRankRow(std::size_t position, const Session& session);
    static std::vector<std::string> formatStats(const Registry& registry);
};

struct Search {
    static bool scanLess(const Session& left, const Session& right);
    static bool rankLess(const Session& left, const Session& right);
    static std::vector<Session> filterSessions(const Registry& registry,
                                               const std::string& domain,
                                               i64 low, i64 high);
    static std::vector<Session> leaderboard(const Registry& registry,
                                            std::size_t limit);
};

}  // namespace engine

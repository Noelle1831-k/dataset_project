#ifndef SPORTGAME_COMMON_HPP
#define SPORTGAME_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <iostream>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
using Params = std::map<std::string, std::string>;

enum class Status {
    Ok = 0,
    Syntax,
    BadArg,
    NotFound,
    Empty,
    Exists,
    BadSport,
    Unknown
};

struct EngineError {
    Status status;
    std::string code;
};

struct ParsedCommand {
    std::string name;
    Params params;
};

struct Performance {
    std::string game;
    i64 score = 0;
    i64 minutes = 0;
    i64 seq = 0;
};

struct Athlete {
    std::string athleteId;
    std::string sport;
    std::map<std::string, Performance> records;
};

enum class JournalKind { Register, Log, Update, Remove };

struct JournalEntry {
    JournalKind kind = JournalKind::Register;
    std::string athleteId;
    std::string game;
    i64 score = 0;
    i64 minutes = 0;
    i64 seq = 0;
};

class JournalLog {
public:
    std::size_t depth() const;
    bool empty() const;
    void record(const JournalEntry &entry);
    bool pop(JournalEntry &out);
    std::vector<JournalEntry> replayPayloads() const;
private:
    std::vector<JournalEntry> entries_;
};

struct UpdateSnapshot {
    Performance record;
    i64 oldScore = 0;
    i64 oldMinutes = 0;
};

class Registry {
public:
    Athlete &lookup(const std::string &athleteId);
    Athlete *find(const std::string &athleteId);
    Athlete &registerProfile(const std::string &athleteId, const std::string &sport);
    Performance logPerformance(const std::string &athleteId, const std::string &game,
                               i64 score, i64 minutes);
    UpdateSnapshot updatePerformance(const std::string &athleteId, const std::string &game,
                                     i64 score, i64 minutes);
    Performance removePerformance(const std::string &athleteId, const std::string &game);
    void dropAthlete(const std::string &athleteId);
    void dropGame(const std::string &athleteId, const std::string &game);
    void restoreGame(const std::string &athleteId, const Performance &record);
    void restoreValues(const std::string &athleteId, const std::string &game,
                       i64 score, i64 minutes, i64 seq);
    std::size_t athleteCount() const;
    std::size_t performanceCount() const;
    const std::unordered_map<std::string, Athlete> &all() const { return athletes_; }
private:
    std::unordered_map<std::string, Athlete> athletes_;
    i64 nextSeq_ = 1;
};

struct Outcome {
    bool ok = true;
    std::vector<std::string> lines;
    std::string error;
    bool stop = false;
};

class OperationEngine {
public:
    explicit OperationEngine(Registry &registry, JournalLog &journal);
    Outcome applyRegister(const Params &params);
    Outcome applyLog(const Params &params);
    Outcome applyUpdate(const Params &params);
    Outcome applyRemove(const Params &params);
    Outcome applyRollback(const Params &params);
    Registry &registry();
private:
    void undo(const JournalEntry &entry);
    Registry &registry_;
    JournalLog &journal_;
};

struct ReportStats {
    i64 games = 0;
    i64 total = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 best = 0;
    i64 worst = 0;
    i64 spread = 0;
    i64 consistency = 0;
    i64 minutes = 0;
    i64 delta = 0;
    i64 outliers = 0;
};

struct RankRow {
    std::string athlete;
    i64 best = 0;
    i64 total = 0;
    i64 games = 0;
};

struct RankingResult {
    std::size_t total = 0;
    std::vector<RankRow> rows;
};

class RankingService {
public:
    explicit RankingService(const Registry &registry);
    RankingResult leaderboard(const std::string &sport, i64 limit) const;
private:
    const Registry &registry_;
};

class MetricsCalculator {
public:
    ReportStats calculate(const std::map<std::string, Performance> &records) const;
    std::string formatReport(const Athlete &athlete, const ReportStats &stats) const;
    std::vector<std::string> formatRank(const std::string &sport,
                                        const RankingResult &result) const;
};

std::string validateSport(const std::string &sport);
Athlete makeAthlete(const std::string &athleteId, const std::string &sport);
Performance makePerformance(const std::string &game, i64 score, i64 minutes, i64 seq);
std::vector<Performance> orderedRecords(const std::map<std::string, Performance> &records);

bool validId(const std::string &text);
i64 decodeInt(const std::string &text);
i64 readBounded(const std::string &text, i64 low, i64 high);
std::string readId(const std::string &text);
bool parseLine(const std::string &line, ParsedCommand &out);
void requireExact(const Params &params, const std::vector<std::string> &keys);
void requireOptional(const Params &params, const std::vector<std::string> &required,
                     const std::vector<std::string> &optional);

std::string statusText(Status status);

} // namespace engine

#endif

#pragma once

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
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

// Portable failure signal: main catches it and prints "ERR <code>".
class EngineError {
public:
    explicit EngineError(const std::string &code) : code_(code) {}
    const std::string &code() const { return code_; }

private:
    std::string code_;
};

constexpr i64 ANGLE_MIN = 0;
constexpr i64 ANGLE_MAX = 180;
constexpr i64 TICK_MIN = 0;
constexpr i64 TICK_MAX = 1000000;
constexpr i64 SCORE_MAX = 10000;
constexpr i64 DEVIATION_SPAN = 180;
constexpr i64 OVEREXTEND_LIMIT = 45;
constexpr std::size_t LOW_SAMPLE_LIMIT = 3;
constexpr std::size_t MAX_TOKENS = 6;

struct Sample {
    i64 tick;
    std::string joint;
    i64 angle;
    i64 deviation;
    i64 accuracy;
};

struct Athlete {
    std::string aid;
    std::string sport;
    i64 lastTick = -1;
    std::vector<Sample> samples;
};

struct ParsedLine {
    std::string command;
    std::vector<std::string> args;
};

struct Stats {
    i64 samples = 0;
    i64 score = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 minValue = 0;
    i64 maxValue = 0;
    i64 spread = 0;
    std::string grade;
    std::string flags;
};

// --- lexer ---------------------------------------------------------------
std::vector<std::string> splitTokens(const std::string &line);
i64 decodeInt(const std::string &text, i64 low, i64 high);
std::string decodeName(const std::string &text, std::size_t limit = 16);
std::string decodeWord(const std::string &text);
void requireArity(const std::vector<std::string> &args, std::size_t expected);
ParsedLine parseLine(const std::string &line);

// --- domain --------------------------------------------------------------
extern const std::vector<std::string> SPORTS;
extern const std::vector<std::string> JOINTS;
extern const std::unordered_map<std::string, i64> JOINT_TARGETS;

bool isSport(const std::string &token);
bool isJoint(const std::string &token);
std::string gradeFor(i64 score);
std::pair<i64, i64> sampleAccuracy(const std::string &joint, i64 angle);
Athlete buildAthlete(const std::string &aid, const std::string &sport);
i64 appendSample(Athlete &athlete, i64 tick, const std::string &joint, i64 angle);
std::vector<std::string> flagsFor(const Athlete &athlete);
std::string flagsText(const std::vector<std::string> &flags);

// --- registry ------------------------------------------------------------
class Registry {
public:
    Registry();
    bool has(const std::string &aid) const;
    Athlete &get(const std::string &aid);
    const Athlete &get(const std::string &aid) const;
    Athlete &add(Athlete athlete);
    i64 storeSample(Athlete &athlete, i64 tick, const std::string &joint, i64 angle);
    std::size_t size() const;
    i64 scoredCount() const;
    std::vector<std::string> orderedIds() const;
    std::vector<Athlete *> allAthletes();
    bool empty() const;
    i64 sampleCount() const;

private:
    std::map<std::string, Athlete> athletes_;
    i64 sampleTotal_ = 0;
};

// --- journal -------------------------------------------------------------
class Journal {
public:
    void record(const std::string &command, const std::vector<std::string> &args);
    std::size_t size() const;
    std::size_t truncate(std::size_t count);
    std::vector<std::string> snapshot() const;
    std::string lastEntry() const;

private:
    std::vector<std::string> entries_;
};

// --- metrics -------------------------------------------------------------
i64 techniqueScore(const Athlete &athlete);
std::vector<i64> angleValues(const Athlete &athlete);
i64 meanAngle(const std::vector<i64> &values);
i64 medianAngle(const std::vector<i64> &values);
i64 percentile(const std::vector<i64> &values, i64 percent);
i64 spreadOf(const std::vector<i64> &values);
Stats evaluateMetrics(const Athlete &athlete);
std::string renderEval(const std::string &aid, const Stats &stats);
std::string renderReport(const std::string &aid, const Stats &stats);
std::string renderRow(const std::string &aid, const Stats &stats);
std::string renderRank(i64 position, const std::string &aid, i64 score);

// --- search --------------------------------------------------------------
std::string resolveSport(const std::string &token);
i64 scoreOf(const Athlete &athlete);
bool passes(const Athlete &athlete, const std::string &sport, i64 minScore);
bool athleteLess(const Athlete *left, const Athlete *right);
std::vector<Athlete *> filterAthletes(Registry &repo, const std::string &sport, i64 minScore);
std::vector<Athlete *> leaderboard(Registry &repo, i64 limit);
std::vector<std::string> renderFilter(Registry &repo, const std::string &sport, i64 minScore);
std::vector<std::string> renderLeaderboard(Registry &repo, i64 limit);

// --- ops ----------------------------------------------------------------
class OperationEngine {
public:
    OperationEngine();
    std::vector<std::string> cmdRegister(const std::vector<std::string> &args);
    std::vector<std::string> cmdCapture(const std::vector<std::string> &args);
    std::vector<std::string> cmdEval(const std::vector<std::string> &args);
    std::vector<std::string> cmdReport(const std::vector<std::string> &args);
    std::vector<std::string> cmdRollback(const std::vector<std::string> &args);
    void applyRegister(const std::string &aid, const std::string &sport, bool record);
    i64 applyCapture(const std::string &aid, i64 tick, const std::string &joint, i64 angle, bool record);
    void rebuild();
    void replay(const std::string &command, const std::vector<std::string> &args);
    Registry &repo() { return repo_; }
    Journal &journal() { return journal_; }
    const Registry &repo() const { return repo_; }
    const Journal &journal() const { return journal_; }

private:
    Registry repo_;
    Journal journal_;
};

}  // namespace engine

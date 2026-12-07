#ifndef COMMON_HPP
#define COMMON_HPP

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
using Tokens = std::vector<std::pair<std::string, std::string>>;

constexpr i64 kMaxFrames = 100000;
constexpr i64 kMaxDurationMs = 86400000;
constexpr i64 kMaxBps = 10000;
constexpr i64 kMaxLeaderboardK = 50;
constexpr std::size_t kMaxTokenLen = 96;
constexpr std::size_t kMaxIntDigits = 12;
constexpr std::size_t kMaxJournalDepth = 128;

enum class Status { Ok, BadArg, NotFound, Empty };

struct ParseError {
    std::string code;
    std::string detail;
    explicit ParseError(const std::string& c, const std::string& d = "") : code(c), detail(d) {}
};

struct MarkResult {
    bool hadPrev = false;
    i64 prev = 0;
};

struct Clip {
    std::string id;
    i64 frames = 0;
    i64 durationMs = 0;
    std::map<i64, i64> marks;
    i64 markCount = 0;
    i64 motionSum = 0;

    MarkResult applyMark(i64 frame, i64 bps);
    MarkResult clearMark(i64 frame);
    bool consistent() const;
};

struct JournalEntry {
    std::string kind;
    std::string clip;
    i64 frame = -1;
    bool hadPrev = false;
    i64 prev = 0;
};

struct ReportStats {
    i64 marks = 0;
    i64 sum = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 peak = -1;
    i64 peakBps = 0;
    i64 coverage = 0;
};

struct TrackStats {
    i64 count = 0;
    i64 mean = 0;
    i64 peak = -1;
    i64 peakBps = 0;
    i64 span = 0;
};

struct PeakSample {
    i64 frame = -1;
    i64 bps = 0;
};

bool registrationOk(i64 frames, i64 durationMs);
Clip buildClip(const std::string& id, i64 frames, i64 durationMs);
std::string labelFor(Status status);

struct Command {
    bool present = false;
    std::string verb;
    Tokens tokens;
};

Command parseLine(const std::string& line);
i64 parseIntStrict(const std::string& text, i64 lo, i64 hi);
std::string parseId(const std::string& text);
std::map<std::string, std::string> decodeArgs(const Tokens& tokens,
                                              const std::vector<std::string>& required,
                                              const std::vector<std::string>& optional = {});

class Registry {
public:
    bool add(const Clip& clip);
    Clip* find(const std::string& id);
    const Clip* find(const std::string& id) const;
    bool remove(const std::string& id);
    std::size_t size() const;
    std::vector<std::string> ids() const;
    i64 totalMarks() const;
    void note(const std::string& event);
    const std::map<std::string, i64>& counters() const;

private:
    std::unordered_map<std::string, Clip> clips_;
    std::vector<std::string> order_;
    std::map<std::string, i64> counters_ = {
        {"adds", 0}, {"marks", 0}, {"deletes", 0}, {"rollbacks", 0}};
};

class Journal {
public:
    void recordAdd(const std::string& clipId);
    void recordMark(const std::string& clipId, i64 frame, const MarkResult& previous);
    std::size_t depth() const;
    bool empty() const;
    const JournalEntry* peek() const;
    bool replayLast(Registry& registry);

private:
    void push(const JournalEntry& entry);
    std::deque<JournalEntry> entries_;
};

using Samples = std::vector<std::pair<i64, i64>>;

Samples scanWindow(const Clip& clip, i64 start, i64 end);
Samples filterFrames(const Clip& clip, i64 minBps, i64 start, i64 end);
Samples leaderboardRows(const Clip& clip, i64 k);
TrackStats trackWindow(const Clip& clip, i64 start, i64 end);
std::vector<std::string> rankLines(const Clip& clip, i64 k);

i64 medianOf(const std::vector<i64>& values);
i64 percentileOf(const std::vector<i64>& values, i64 percent);
PeakSample peakSample(const Clip& clip);
ReportStats evaluateReport(const Clip& clip);
std::vector<std::string> renderReport(const Clip& clip);
std::vector<std::string> renderFrameLines(const std::string& clipId, const Samples& rows);

class Engine {
public:
    Engine(Registry& registry, Journal& journal);
    std::vector<std::string> dispatch(const std::string& verb, const Tokens& tokens);

private:
    std::vector<std::string> add(const Tokens& tokens);
    std::vector<std::string> mark(const Tokens& tokens);
    std::vector<std::string> track(const Tokens& tokens);
    std::vector<std::string> filter(const Tokens& tokens);
    std::vector<std::string> leaderboard(const Tokens& tokens);
    std::vector<std::string> report(const Tokens& tokens);
    std::vector<std::string> rollback(const Tokens& tokens);
    Clip& requireClip(const std::string& rawId);
    std::pair<i64, i64> windowFor(const Clip& clip, const std::map<std::string, std::string>& args);

    Registry& registry_;
    Journal& journal_;
};

}  // namespace engine

#endif

#ifndef FMJ_COMMON_HPP
#define FMJ_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, Syntax, BadArg, NotFound, Empty, Duplicate, NoHistory, UnknownCmd };

struct Track {
    std::string id;
    std::string member;
    std::string instrument;
    i64 tempo = 0;
    i64 bars = 0;
    i64 level = 0;
};

struct Args {
    std::vector<std::pair<std::string, std::string>> items;

    bool has(const std::string &key) const;
    std::string get(const std::string &key, const std::string &fallback = "") const;
};

struct Outcome {
    std::vector<std::string> lines;
    Status status = Status::Ok;
};

constexpr i64 kTempoMin = 40;
constexpr i64 kTempoMax = 240;
constexpr i64 kBarsMin = 1;
constexpr i64 kBarsMax = 64;
constexpr i64 kLevelMin = 1;
constexpr i64 kLevelMax = 5;
constexpr i64 kHarmonyLow = 60;
constexpr i64 kHarmonyHigh = 120;
constexpr i64 kMaxAbs = 1000000000;

std::string toUpper(const std::string &text);
std::string toLower(const std::string &text);
std::string statusCode(Status status);

bool isName(const std::string &text);
bool toInt(const std::string &raw, i64 low, i64 high, i64 &out);
bool splitLine(const std::string &line, std::string &cmd,
               std::vector<std::string> &tokens, Status &err);
bool decodeArgs(const std::vector<std::string> &tokens,
                const std::vector<std::string> &allowed,
                const std::vector<std::string> &required,
                Args &args, Status &err);
bool knownCommand(const std::string &cmd);
const std::vector<std::string> &allowedKeys(const std::string &cmd);
const std::vector<std::string> &requiredKeys(const std::string &cmd);

const std::vector<std::string> &instrumentOrder();
bool validInstrument(const std::string &name, std::string &canonical);
i64 instrumentBonus(const std::string &instrument);
i64 trackScore(const Track &track);
bool inHarmonyWindow(const Track &track);
Status buildTrack(const std::string &id, const std::string &member,
                  const std::string &instrument, i64 tempo, i64 bars, i64 level,
                  Track &out);

class Registry {
public:
    bool has(const std::string &id) const;
    bool empty() const;
    std::size_t size() const;
    const Track *lookup(const std::string &id) const;
    Track *lookupMutable(const std::string &id);
    void insert(const Track &track);
    void erase(const std::string &id);
    std::vector<Track> allTracks() const;
    std::size_t distinctInstruments() const;
    std::map<std::string, Track> snapshot() const;
    void restore(const std::map<std::string, Track> &state);

private:
    std::map<std::string, Track> tracks_;
    std::map<std::string, i64> counts_;

    void bump(const std::string &instrument, i64 delta);
};

class JournalLog {
public:
    void record(const std::map<std::string, Track> &state);
    std::size_t depth() const;
    i64 revisions() const;
    std::map<std::string, Track> rewind(std::size_t steps);

private:
    std::deque<std::map<std::string, Track>> snapshots_;
    i64 revisions_ = 0;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, JournalLog &journal);
    Outcome registerTrack(const Args &args);
    Outcome updateTrack(const Args &args);
    Outcome removeTrack(const Args &args);
    Outcome rollback(const Args &args);

private:
    Registry &registry_;
    JournalLog &journal_;
};

std::vector<Track> sortTracks(std::vector<Track> tracks, const std::string &mode);
bool acceptsTrack(const Track &track, const std::string &instrument,
                  bool hasMinLevel, i64 minLevel, bool hasMaxTempo, i64 maxTempo);
std::vector<Track> filterTracks(const std::vector<Track> &tracks,
                                const std::string &instrument,
                                bool hasMinLevel, i64 minLevel,
                                bool hasMaxTempo, i64 maxTempo,
                                const std::string &mode);
std::vector<Track> topK(const std::vector<Track> &tracks, i64 limit);

std::vector<i64> barsValues(const std::vector<Track> &tracks);
std::vector<i64> tempoValues(const std::vector<Track> &tracks);
i64 meanScore(const std::vector<Track> &tracks);
i64 medianBars(const std::vector<i64> &values);
i64 p90Tempo(const std::vector<i64> &values);
i64 outlierCount(const std::vector<Track> &tracks, i64 mean);
i64 harmonyBps(const std::vector<Track> &tracks);
std::string renderRow(const Track &track);
std::vector<std::string> renderRows(const std::vector<Track> &tracks);
std::string renderTrack(const Track &track);
std::string renderRank(i64 rank, const Track &track);
Outcome renderReport(const Registry &registry, const JournalLog &journal);
std::vector<std::string> renderFilter(const std::vector<Track> &rows);
std::vector<std::string> renderLeaderboard(const std::vector<Track> &rows);

}  // namespace engine

#endif  // FMJ_COMMON_HPP

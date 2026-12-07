#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <charconv>
#include <cstdint>
#include <cstdio>
#include <deque>
#include <initializer_list>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty, Range, Duplicate };

struct Pair {
    std::string key;
    std::string value;
};

struct ParsedLine {
    std::string command;
    std::vector<Pair> pairs;
};

struct Track {
    std::string id;
    std::string genre;
    i64 confidence = 0;
    i64 energy = 0;
    i64 tempo = 0;
};

struct Undo {
    std::string operation;
    std::string id;
    bool has_prior = false;
    Track prior;
};

struct FilterSpec {
    bool has_genre = false;
    std::string genre;
    bool has_min_confidence = false;
    i64 min_confidence = 0;
    bool has_max_confidence = false;
    i64 max_confidence = 10000;
    bool has_min_energy = false;
    i64 min_energy = 0;
    bool has_max_energy = false;
    i64 max_energy = 100;
    bool has_max_tempo = false;
    i64 max_tempo = 300;
    std::string sort_field = "id";
    std::string direction = "asc";
    bool has_limit = false;
    i64 limit = 0;
};

struct Summary {
    i64 count = 0;
    i64 mean_confidence = 0;
    i64 median_confidence = 0;
    i64 p90_confidence = 0;
    i64 high = 0;
};

struct LeaderboardResult {
    std::vector<Track> eligible;
    std::vector<Track> top;
};

Status parseLine(const std::string &line, ParsedLine &out);
bool parseInteger(const std::string &text, i64 &value);
bool validId(const std::string &text);
bool validKey(const std::string &text);
const std::string *findValue(const std::vector<Pair> &pairs, const std::string &key);
bool exactKeys(const std::vector<Pair> &pairs, std::initializer_list<const char *> keys);
bool subsetKeys(const std::vector<Pair> &pairs, std::initializer_list<const char *> keys);

bool genreValid(const std::string &genre);
bool rangesValid(i64 confidence, i64 energy, i64 tempo);
Track makeTrack(const std::string &id, const std::string &genre, i64 confidence,
                i64 energy, i64 tempo);
Track applyUpdates(const Track &track, const std::map<std::string, i64> &changes);
std::string tierFor(i64 confidence);

class Registry {
public:
    bool add(const Track &track);
    bool get(const std::string &id, Track &out) const;
    bool remove(const std::string &id, Track &out);
    bool replace(const Track &track);
    void putBack(const Track &track);
    std::vector<Track> all() const;
    std::size_t size() const;
    i64 operationCount() const;

private:
    std::unordered_map<std::string, Track> tracks_;
    i64 operations_ = 0;
};

class JournalLog {
public:
    void record(const std::string &operation, const std::string &id);
    void record(const std::string &operation, const std::string &id, const Track &prior);
    bool pop(Undo &out);
    std::size_t depth() const;
    i64 applied() const;

private:
    std::deque<Undo> entries_;
    i64 applied_ = 0;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, JournalLog &journal);
    Status registerTrack(const std::string &id, const std::string &genre, i64 confidence,
                         i64 energy, i64 tempo, std::string &line);
    Status updateTrack(const std::string &id, const std::map<std::string, i64> &changes,
                       std::string &line);
    Status removeTrack(const std::string &id, std::string &line);
    Status rollback(std::string &line);

private:
    Registry &registry_;
    JournalLog &journal_;
};

bool matchesFilter(const Track &track, const FilterSpec &spec);
std::vector<Track> filterTracks(const std::vector<Track> &tracks, const FilterSpec &spec);
LeaderboardResult rankTracks(const std::vector<Track> &tracks, const std::string &metric,
                             const std::string &genre, bool has_genre, i64 limit);

i64 meanInt(const std::vector<i64> &values);
i64 lowerMedian(const std::vector<i64> &values);
i64 percentile90(const std::vector<i64> &values);
Summary summarize(const std::vector<Track> &tracks);
std::string renderSummary(const Summary &summary);
std::string renderTrack(const Track &track);

int runCli(std::istream &input, std::ostream &output);

} // namespace engine

#endif

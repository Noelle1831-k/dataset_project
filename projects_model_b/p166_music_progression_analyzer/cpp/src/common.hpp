#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <initializer_list>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
using Args = std::map<std::string, std::string>;

class EngineError {
public:
    explicit EngineError(std::string codeValue) : code(std::move(codeValue)) {}
    const std::string &reason() const { return code; }
private:
    std::string code;
};

struct ParsedLine {
    std::string command;
    Args args;
};

ParsedLine parseLine(const std::string &raw);
i64 parseInteger(const std::string &text, i64 low, i64 high);
bool hasArg(const Args &args, const std::string &key);
void requireArgs(const Args &args, std::initializer_list<const char *> keys);
void rejectUnknown(const Args &args, const std::set<std::string> &allowed);

struct Note {
    std::string name;
    int pitch;
};

struct Chord {
    std::string root;
    int pitch;
    std::string quality;
};

struct Track {
    std::string ident;
    std::string key;
    std::string mode;
    std::vector<Chord> chords;
    i64 tension = 0;
    i64 complexity = 0;
    i64 density = 0;
    int length() const { return static_cast<int>(chords.size()); }
};

Note decodeNote(const std::string &raw);
bool validId(const std::string &ident);
bool qualityValid(const std::string &quality);
int qualityWeight(const std::string &quality);
const std::vector<std::string> &qualityOrder();
std::vector<Chord> parseChords(const std::string &raw);
std::string chordText(const Chord &chord);
std::string progressionText(const std::vector<Chord> &chords);
Track buildTrack(const std::string &ident, const std::string &key,
                 const std::string &mode, const std::vector<Chord> &chords);

struct RegistryState {
    i64 version = 0;
    std::map<std::string, Track> tracks;
};

class Registry {
public:
    const Track *find(const std::string &ident) const;
    Track *find(const std::string &ident);
    void insert(const Track &track);
    void replace(const Track &track);
    void remove(const std::string &ident);
    int count() const;
    std::vector<Track> values() const;
    RegistryState snapshot() const;
    void restore(const RegistryState &state);
    std::pair<int, int> counters() const;
    i64 version() const { return version_; }
    void bumpVersion() { version_ += 1; }
private:
    std::map<std::string, Track> tracks_;
    i64 version_ = 0;
};

class Journal {
public:
    void record(const RegistryState &state);
    int count() const;
    bool canRollback(int steps) const;
    RegistryState rollback(Registry &registry, int steps);
private:
    std::vector<RegistryState> entries_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, Journal &journal);
    std::vector<std::string> define(const Args &args);
    std::vector<std::string> update(const Args &args);
    std::vector<std::string> remove(const Args &args);
    std::vector<std::string> rollback(const Args &args);
private:
    Registry &registry_;
    Journal &journal_;
};

std::vector<std::string> applyFilter(const Registry &registry, const Args &args);
std::string renderTrack(const Track &track);
i64 integerMean(const std::vector<i64> &values);
i64 integerMedian(const std::vector<i64> &values);
std::string metricLine(const std::string &label, const std::vector<i64> &values);
std::vector<std::string> applyReport(const Registry &registry, const Args &args);

} // namespace engine

#endif

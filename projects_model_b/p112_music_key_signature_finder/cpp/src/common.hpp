#ifndef KEY_FINDER_COMMON_HPP
#define KEY_FINDER_COMMON_HPP

#include <algorithm>
#include <array>
#include <cctype>
#include <cstdint>
#include <deque>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, Syntax, BadArg, NotFound, Conflict, Range, Empty };

struct CliError {
    Status status;
    std::string detail;
};

constexpr int MAX_ID = 32;
constexpr int MAX_NOTES = 64;

struct Track {
    std::string id;
    std::vector<int> notes;
    bool analyzed = false;
    int tonic = -1;
    std::string mode;
    int confidence = 0;
    int signature = 0;
};

struct Analysis {
    int tonic = 0;
    std::string mode;
    i64 score = 0;
    int confidence = 0;
    int signature = 0;
    int tonicHits = 0;
    int uniqueDegrees = 0;
};

struct Line {
    bool present = false;
    std::string command;
    std::map<std::string, std::string> fields;
};

constexpr std::array<int, 7> MAJOR_INTERVALS = {0, 2, 4, 5, 7, 9, 11};
constexpr std::array<int, 7> MINOR_INTERVALS = {0, 2, 3, 5, 7, 8, 10};
inline const std::array<std::string, 12> PITCH_NAMES = {
    "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"
};

inline std::string errorCode(Status status) {
    switch (status) {
        case Status::BadArg: return "ARG";
        case Status::Syntax: return "SYNTAX";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Conflict: return "CONFLICT";
        case Status::Range: return "RANGE";
        case Status::Empty: return "EMPTY";
        default: return "SYNTAX";
    }
}

namespace lex {
Line tokenizeLine(const std::string& raw);
void requireFields(const Line& line, const std::vector<std::string>& required,
                   const std::vector<std::string>& optional);
bool hasField(const Line& line, const std::string& name);
const std::string& field(const Line& line, const std::string& name);
i64 decodeInt(const std::string& text, i64 low, i64 high);
std::string decodeId(const std::string& text);
std::string decodeMode(const std::string& text);
int decodeTonic(const std::string& text);
std::vector<int> decodeNotes(const std::string& text);
}

namespace dom {
Track buildTrack(const std::string& id, const std::vector<int>& notes);
int signatureIndex(int tonic, const std::string& mode);
std::string formatSignature(int index);
const std::array<int, 7>& scaleFor(const std::string& mode);
}

class Registry {
public:
    bool contains(const std::string& id) const;
    const Track& require(const std::string& id) const;
    Track& requireMutable(const std::string& id);
    void add(const Track& track);
    void replace(const Track& track);
    void drop(const std::string& id);
    void updateNotes(const std::string& id, const std::vector<int>& notes);
    i64 bumpRevision();
    i64 revision() const;
    void setRevision(i64 value);
    std::vector<std::string> activeIds() const;
    std::vector<Track> allTracks() const;
    int count() const;
    i64 noteTotal() const;

private:
    std::unordered_map<std::string, Track> tracks_;
    i64 revision_ = 0;
    i64 totalNotes_ = 0;
};

struct JournalEntry {
    std::string kind;
    std::string id;
    Track prior;
    bool existed = false;
    i64 priorRevision = 0;
};

class Journal {
public:
    void record(const std::string& kind, const Track* prior, bool existed,
                i64 revision, const std::string& id);
    std::size_t depth() const;
    i64 rollback(Registry& registry, int steps);
    std::string lastKind() const;

private:
    std::deque<JournalEntry> entries_;
};

namespace search {
std::vector<Track> filterTracks(const std::vector<Track>& tracks, bool modeSet,
                                const std::string& mode, bool tonicSet,
                                int tonic, int minConfidence);
std::vector<Track> leaderboard(const std::vector<Track>& tracks, int limit,
                               bool modeSet, const std::string& mode);
}

struct Rollup {
    int avg = 0;
    int median = 0;
    int p90 = 0;
    int outliers = 0;
};

namespace metrics {
std::string keyToken(int tonic, const std::string& mode);
Analysis inferKey(const std::vector<int>& notes);
int median(std::vector<int> values);
int percentile(std::vector<int> values, int percent);
Rollup rollup(const std::vector<Track>& tracks);
}

class Engine {
public:
    std::vector<std::string> registerTrack(const std::string& id, const std::vector<int>& notes);
    std::vector<std::string> updateTrack(const std::string& id, const std::vector<int>& notes);
    std::vector<std::string> removeTrack(const std::string& id);
    std::vector<std::string> analyze(const std::string& id);
    std::vector<std::string> filterTracks(bool modeSet, const std::string& mode,
                                          bool tonicSet, int tonic, int minConfidence);
    std::vector<std::string> leaderboard(int limit, bool modeSet, const std::string& mode);
    std::vector<std::string> rollback(int steps);

private:
    Registry registry_;
    Journal journal_;
};
}

#endif

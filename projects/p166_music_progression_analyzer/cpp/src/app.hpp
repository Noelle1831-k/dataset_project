#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <string>
#include <vector>
#include <map>

constexpr int MAX_TRACKS = 32;
constexpr int MAX_CHORDS = 24;
constexpr int MAX_HISTORY = 64;

extern const int QUALITY_TENSION[7];
extern const int MAJOR_SCALE[7];
extern const int MINOR_SCALE[7];

struct Chord {
    int pc;
    int qual;
};

struct Track {
    std::string tid;
    int root;
    std::string mode;
    int tempo;
    std::vector<Chord> chords;
    int length() const;
    Track clone() const;
};

struct Store {
    std::map<std::string, Track> tracks;
    std::vector<std::string> order;
    Track *get(const std::string &tid);
    bool exists(const std::string &tid) const;
    int count() const;
    void put(const Track &track);
    void remove(const std::string &tid);
    void restore(const std::string &tid, const Track *snapshot);
    std::vector<Track> allTracks() const;
};

struct HistoryEntry {
    std::string tid;
    bool has_snapshot;
    Track snapshot;
};

struct History {
    int limit;
    std::vector<HistoryEntry> entries;
    History();
    int depth() const;
    void record(const std::string &tid, const Track *snapshot);
    int rollback(Store &store, int count);
};

struct Pattern {
    int count;
    int first;
    int second;
};

struct Metrics {
    int distinct;
    int motion;
    int tension;
    int cadence;
    int complexity;
};

struct RankRow {
    int score;
    int length;
    std::string tid;
};

std::vector<std::string> tokenizeLine(const std::string &line);
bool parseIntStrict(const std::string &token, long long &out);
bool validId(const std::string &token);
int parseNote(const std::string &token);
std::string noteName(int pc);
bool parseChord(const std::string &token, Chord &out);
std::string canonicalChord(const Chord &chord);

std::vector<std::string> executeLoad(Store &store, History &hist, const std::vector<std::string> &args);
std::vector<std::string> executeAppend(Store &store, History &hist, const std::vector<std::string> &args);
std::vector<std::string> executeSet(Store &store, History &hist, const std::vector<std::string> &args);
std::vector<std::string> executeDel(Store &store, History &hist, const std::vector<std::string> &args);
std::vector<std::string> executeUndo(Store &store, History &hist, const std::vector<std::string> &args);

int chordTension(int pc, int qual, int key_root, const std::string &mode);
std::string romanNumeral(int pc, int key_root, const std::string &mode, int qual);
std::vector<std::string> chordRows(const Track &track, int lo = 0, int hi = -1);
Pattern intervalPattern(const std::vector<Chord> &chords);

Metrics computeMetrics(const Track &track);
std::vector<std::string> analyzeTrack(const Track &track);
std::vector<std::string> analyzeAll(Store &store);

int trackScore(const Track &track);
std::vector<RankRow> orderedTracks(Store &store);
std::vector<std::string> executeRank(Store &store, long long k);

std::vector<std::string> dispatchCommand(Store &store, History &hist, const std::vector<std::string> &tokens);

#endif

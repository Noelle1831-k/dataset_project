#ifndef APP_HPP
#define APP_HPP

#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include <algorithm>
#include <iostream>
#include <utility>

typedef long long ll;

const int MAX_TRACKS = 64;
const int MAX_CUES = 2000;
const ll MAX_OFFSET = 2000000;
const int MIN_BP = 5000;
const int MAX_BP = 20000;
const int ACTIVE = 1;
const int DROPPED = 0;

struct Cue {
    ll start;
    ll end;
    ll text;
};

struct Track {
    std::string tid;
    ll videoHash;
    int fps;
    int cap;
    std::vector<Cue> cues;
    ll offset;
    int bp;
    int state;
};

struct Record {
    std::string kind;
    std::string tid;
    ll prevA;
    ll prevB;
};

struct UndoLog {
    std::vector<Record> records;
    void push(const std::string &kind, const std::string &tid, ll prevA, ll prevB);
    int depth() const;
    std::string undo(struct Store &store);
};

struct Store {
    std::vector<Track> tracks;
    Track *find(const std::string &tid);
    Track *raw(const std::string &tid);
    bool exists(const std::string &tid) const;
    Track *acquire(const std::string &tid, ll videoHash, int fps, int cap);
    int activeCount() const;
    std::vector<Track *> activeTracks();
};

bool tokenize(const std::string &line, std::vector<std::string> &parts);
bool parseBounded(const std::string &token, ll low, ll high, ll &out);
bool parseIdent(const std::string &token, std::string &out);
bool arity(const std::vector<std::string> &args, size_t expected);

ll scaledTime(ll raw, int bp);
ll effectiveStart(const Track &track, const Cue &cue);
ll effectiveEnd(const Track &track, const Cue &cue);
ll effectiveDuration(const Track &track, const Cue &cue);

std::string doLoad(Store &store, UndoLog &log, const std::vector<std::string> &args);
std::string doCue(Store &store, UndoLog &log, const std::vector<std::string> &args);
std::string doShift(Store &store, UndoLog &log, const std::vector<std::string> &args);
std::string doDrift(Store &store, UndoLog &log, const std::vector<std::string> &args);
std::string doDrop(Store &store, UndoLog &log, const std::vector<std::string> &args);

std::vector<std::string> doQuery(Store &store, const std::vector<std::string> &args);
std::vector<std::string> doTop(Store &store, const std::vector<std::string> &args);
std::vector<std::string> doStats(Store &store, const std::vector<std::string> &args);
std::string formatStats(const Track &track);
ll totalTimeline(Store &store);
const Track *bestTrack(Store &store);

std::vector<std::string> dispatch(Store &store, UndoLog &log, const std::vector<std::string> &parts);

#endif

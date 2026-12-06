#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <string>
#include <vector>

namespace jam {

inline const std::string ERR_SYNTAX = "SYNTAX";
inline const std::string ERR_ARG = "ARG";
inline const std::string ERR_RANGE = "RANGE";
inline const std::string ERR_DUP = "DUP";
inline const std::string ERR_MISSING = "MISSING";
inline const std::string ERR_EMPTY = "EMPTY";

const int DEFAULT_VOLUME = 70;
const int DEFAULT_MUTED = 0;
const int MAX_UNDO = 64;

struct Track {
    std::string id;
    std::string instrument;
    int tempo;
    int start;
    int duration;
    int volume;
    int muted;
};

struct Lane {
    int end;
    std::vector<Track> rows;
};

struct ListArgs {
    std::string err;
    bool hasInstrument;
    std::string instrument;
    std::string sortKey;
    int limit;
};

struct Stats {
    int count;
    long long totalDuration;
    int meanTempo;
    int medianDuration;
    int minTempo;
    int maxTempo;
    int muted;
    int instruments;
    long long totalScore;
};

struct UndoRecord {
    std::string op;
    std::string id;
    std::string field;
    std::string prevText;
    int prev;
    Track track;
};

class Store {
public:
    std::map<std::string, Track> tracks;
    bool add(const Track &track);
    Track *get(const std::string &id);
    bool remove(const std::string &id, Track &out);
    int count() const;
    std::vector<Track> all() const;
    std::vector<std::string> ids() const;
};

class History {
public:
    std::vector<UndoRecord> records;
    void push(const UndoRecord &record);
    bool pop(UndoRecord &out);
    int size() const;
};

std::vector<std::string> tokenize(const std::string &line);
bool isLetterChar(char ch);
bool isDigitChar(char ch);
bool isAlnumChar(char ch);
bool isIntToken(const std::string &tok);
bool parseInteger(const std::string &tok, long long &out);
bool parseBounded(const std::string &tok, int low, int high, int &out);
bool isInstrument(const std::string &tok);
bool isField(const std::string &tok);
bool validId(const std::string &tok);
std::string toLower(const std::string &text);

Track makeTrack(const std::string &id, const std::string &instrument, int tempo,
                int start, int duration, int volume, int muted);
int trackScore(const Track &track);

std::string fieldValue(const std::string &field, const std::string &tok, int &out);
void setFieldInt(Track &track, const std::string &field, int value);
std::vector<std::string> doAdd(Store &store, History &hist, const std::vector<std::string> &tokens);
std::vector<std::string> doSet(Store &store, History &hist, const std::vector<std::string> &tokens);
std::vector<std::string> doDel(Store &store, History &hist, const std::vector<std::string> &tokens);

bool applyInverse(Store &store, const UndoRecord &record);
std::vector<std::string> doUndo(Store &store, History &hist, const std::vector<std::string> &tokens);

std::string formatTrack(const Track &track);
ListArgs parseListArgs(const std::vector<std::string> &tokens);
std::vector<Track> filterTracks(const Store &store, bool hasInstrument, const std::string &instrument);
std::vector<std::string> doList(const Store &store, const std::vector<std::string> &tokens);
std::vector<std::string> doMix(const std::vector<Track> &rows);
long long totalScore(const std::vector<Track> &rows);

long long sortValue(const Track &track, const std::string &key);
std::vector<Track> order(const std::vector<Track> &rows, const std::string &key, bool descending);
std::vector<Track> topK(const std::vector<Track> &rows, const std::string &key, int k, bool descending);
void packLanes(const std::vector<Track> &rows, std::vector<Lane> &lanes, int &span);

int lowerMedian(std::vector<int> values);
Stats computeStats(const std::vector<Track> &rows);
std::string formatStats(const Stats &st);
std::vector<std::string> doStats(const Store &store, const std::vector<std::string> &tokens);

std::vector<std::string> dispatch(Store &store, History &hist, const std::vector<std::string> &tokens);
std::vector<std::string> run(std::istream &in);

}  // namespace jam

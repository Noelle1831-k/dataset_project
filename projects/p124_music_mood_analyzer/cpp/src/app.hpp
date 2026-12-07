#ifndef APP_HPP
#define APP_HPP

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>

struct Track {
    std::string id;
    int tempo;
    int energy;
    int valence;
    int acoustic;
    int score;
    std::string mood;
    Track();
    Track(const std::string &trackId, int t, int e, int v, int a);
    void recompute();
    int tempoScaled() const;
    std::vector<int> features() const;
};

struct Store {
    std::map<std::string, Track> tracks;
    int revision;
    Store();
    bool has(const std::string &trackId) const;
    const Track *get(const std::string &trackId) const;
    void put(const Track &track);
    bool remove(const std::string &trackId);
    int count() const;
    std::vector<Track> all() const;
};

struct HistoryEntry {
    std::string op;
    std::string trackId;
    bool present;
    Track snapshot;
    HistoryEntry();
    HistoryEntry(const std::string &opName, const std::string &id, bool had, const Track &pre);
};

struct History {
    std::vector<HistoryEntry> entries;
    int records;
    History();
    void recordAdd(const std::string &trackId, bool present, const Track &pre);
    void recordSet(const std::string &trackId, bool present, const Track &pre);
    void recordDel(const std::string &trackId, bool present, const Track &pre);
    void push(const HistoryEntry &entry);
    int depth() const;
    bool empty() const;
    bool pop(HistoryEntry &out);
};

struct Stats {
    int count;
    long long total;
    int mean;
    int maximum;
    int minimum;
    std::map<std::string, int> histogram;
    Stats();
};

std::vector<std::string> tokenize(const std::string &line);
bool parseInt(const std::string &text, int &out);
bool validId(const std::string &text);
std::string upperCase(const std::string &text);
bool validateTrackArgs(const std::vector<std::string> &tokens, Track &out, std::string &err);

std::string classify(int score, int energy, int valence);

bool addTrack(Store &store, History &history, const std::string &trackId,
              const std::vector<int> &features, Track &out);
bool setTrack(Store &store, History &history, const std::string &trackId,
              const std::vector<int> &features, Track &out);
bool deleteTrack(Store &store, History &history, const std::string &trackId);
void applySnapshot(Store &store, const HistoryEntry &entry);
bool invariantOk(const Track &track);

std::vector<Track> filterByMood(const std::vector<Track> &tracks, const std::string &mood);
bool resolveMood(const std::string &text, std::string &out);
std::string formatShow(const Track &track);
std::vector<std::string> formatList(const Store &store, const std::string &mood, bool useMood);
std::string summarizeIds(const std::vector<Track> &tracks);

bool better(const Track &left, const Track &right);
std::vector<Track> insertionSort(const std::vector<Track> &tracks);
std::vector<std::string> rankTracks(const std::vector<Track> &tracks, int k, int &actual);

Stats computeStats(const std::vector<Track> &tracks);
std::string formatStats(const Stats &stats);
int moodCount(const Stats &stats, const std::string &mood);
std::string dominantMood(const Stats &stats);
int spreadOf(const Stats &stats);

int main(void);

#endif

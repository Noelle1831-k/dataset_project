#ifndef APP_HPP
#define APP_HPP

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <vector>
#include <map>

struct Track {
    int id;
    int bpm;
    int energy;
    int acoustic;
    int valence;
    int duration;
    Track();
    Track(int trackId, int tempo, int eng, int aco, int val, int dur);
    Track copy() const;
};

struct Store {
    std::map<int, Track> tracks;
    int count() const;
    bool has(int trackId) const;
    Track *get(int trackId);
    bool add(const Track &track);
    bool remove(int trackId);
    std::vector<Track> ordered() const;
};

struct Action {
    std::string op;
    int trackId;
    bool hasBefore;
    Track before;
};

struct History {
    std::vector<Action> stack;
    void record(const std::string &op, int trackId, bool hasBefore, const Track &before);
    bool undo(Store &store, std::string &op, int &trackId);
};

struct Prediction {
    std::string genre;
    int confidence;
    int runner;
    int margin;
};

struct QueryItem {
    Track track;
    Prediction prediction;
};

struct Stats {
    int count;
    int avgBpm;
    int avgEnergy;
    int avgAcoustic;
    int avgValence;
    int avgDuration;
    std::string topGenre;
    int topCount;
    int avgConfidence;
};

bool tokenizeLine(const std::string &line, std::vector<std::string> &tokens);
bool parseIntText(const std::string &text, long long &value);
bool parseId(const std::string &text, int &value);
bool parseField(const std::string &text, int low, int high, int &value);
bool parseTrackArgs(const std::vector<std::string> &args, std::vector<int> &fields);
bool parseGenre(const std::string &text, std::string &genre);
std::string commandName(const std::vector<std::string> &tokens);

bool addTrack(Store &store, History &history, const std::vector<std::string> &args,
              Track &out, std::string &error);
bool updateTrack(Store &store, History &history, const std::vector<std::string> &args,
                 Track &out, std::string &error);
bool deleteTrack(Store &store, History &history, const std::vector<std::string> &args,
                 int &trackId, std::string &error);

int distanceTo(const Track &track, const std::vector<int> &profile);
Prediction classify(const Track &track);
std::vector<QueryItem> allPredictions(Store &store, Prediction (*classifier)(const Track &));
std::vector<QueryItem> matching(Store &store, const std::string &genreFilter,
                                Prediction (*classifier)(const Track &));
std::map<std::string, int> countsByGenre(Store &store, Prediction (*classifier)(const Track &));
void topGenre(const std::map<std::string, int> &counts, std::string &genre, int &count);
std::vector<QueryItem> ranked(Store &store, const std::string &genreFilter, int limit);

int averageValue(int total, int count);
Stats computeStats(Store &store);
std::string formatStats(const Stats &stats);

std::vector<std::string> handleCommand(Store &store, History &history,
                                       const std::vector<std::string> &tokens);
int runEngine();

#endif

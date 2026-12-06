#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <map>
#include <queue>
#include <string>
#include <utility>
#include <vector>

const int OBS_HOURS = 24;
const int MAX_SEGMENTS = 200;
const int MAX_INCIDENTS = 32;
const int MAX_SCORE = 20000;
const int INCIDENT_WINDOW = 4;
const int MAX_FRAMES = 32;

struct Incident {
    int hour;
    int severity;
};

struct Segment {
    std::string sid;
    std::string from;
    std::string to;
    int length;
    int capacity;
    int obsCnt[OBS_HOURS];
    int obsSum[OBS_HOURS];
    std::vector<Incident> incidents;

    Segment();
    Segment(const std::string &id, const std::string &src, const std::string &dst,
            int len, int cap);
    void addObservation(int hour, int flow);
};

struct Store {
    std::map<std::string, Segment> segments;
    int obsTotal;
    int incTotal;

    Store();
    int size() const;
    bool full() const;
    bool has(const std::string &sid) const;
    Segment *get(const std::string &sid);
    const Segment *get(const std::string &sid) const;
    void insert(const Segment &segment);
    std::vector<std::string> ids() const;
    std::vector<Segment> allSegments() const;
    std::vector<Segment> outgoing(const std::string &node) const;
};

struct UndoStack {
    std::vector<Store> frames;
    std::size_t limit;

    UndoStack();
    void push(const Store &store);
    bool empty() const;
    bool undo(Store &out);
    int depth() const;
    void clear();
};

std::vector<std::string> tokenize(const std::string &line);
bool parseInteger(const std::string &text, long long &value);
bool parseBounded(const std::string &text, int low, int high, int &value);
bool validId(const std::string &text);
bool checkArity(const std::vector<std::string> &tokens, std::size_t expected);

std::string cmdAdd(Store &store, UndoStack &undo, const std::vector<std::string> &tokens);
std::string cmdObs(Store &store, UndoStack &undo, const std::vector<std::string> &tokens);
std::string cmdInc(Store &store, UndoStack &undo, const std::vector<std::string> &tokens);

int hourAverage(const Segment &segment, int hour);
int incidentPenalty(const Segment &segment, int hour);
int predictScore(const Segment &segment, int hour);
int travelCost(const Segment &segment, int hour);
bool shortestPath(const Store &store, const std::string &source,
                  const std::string &target, int hour, long long &cost,
                  int &hops, std::vector<std::string> &path);

std::vector<std::pair<int, std::string>> scoreRows(const Store &store, int hour);
std::vector<std::pair<int, std::string>> topK(const Store &store, int k, int hour);
std::vector<std::string> formatRank(const Store &store, int k, int hour);

std::vector<int> collectScores(const Store &store, int hour);
int integerMean(const std::vector<int> &values);
int integerMedian(const std::vector<int> &values);
int peakScore(const std::vector<int> &values);
std::string formatStats(const Store &store, int hour);

#endif

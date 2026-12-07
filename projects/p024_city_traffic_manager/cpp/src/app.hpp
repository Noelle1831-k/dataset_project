#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>

using ll = long long;

struct Road {
    std::string id;
    std::string src;
    std::string dst;
    ll cap = 0;
    ll demand = 0;
    ll cost = 0;
    ll queue = 0;
    ll flow = 0;
    ll moved = 0;
};

struct Signal {
    std::string node;
    ll green = 0;
    ll cycle = 0;
};

struct City {
    bool initialized = false;
    ll budget = 0;
    ll tick = 0;
    std::vector<Road> roads;
    std::vector<Signal> signals;
    ll arrived = 0;
    ll moved = 0;
    ll delay = 0;
    ll peak = 0;
};

ll totalQueued(const City &city);
ll roadIndex(const City &city, const std::string &id);
Road *findRoad(City &city, const std::string &id);
Signal *findSignal(City &city, const std::string &node);
ll recordPeak(City &city);

struct StepSnap {
    ll tick = 0;
    ll arrived = 0;
    ll moved = 0;
    ll delay = 0;
    ll peak = 0;
    std::vector<ll> queues;
    std::vector<ll> flows;
    std::vector<ll> moveds;
};

struct Action {
    std::string kind;
    std::string id;
    ll cost = 0;
    Road road;
    ll index = 0;
    ll refund = 0;
    std::string node;
    bool hadPrev = false;
    Signal prev;
    StepSnap snap;
};

struct Recorder {
    std::vector<Action> stack;
};

void recordAdd(Recorder &rec, const std::string &id, ll cost);
void recordDrop(Recorder &rec, const Road &road, ll index, ll refund);
void recordSignal(Recorder &rec, const std::string &node, const Signal *prev);
void recordStep(Recorder &rec, const StepSnap &snap);
std::string undo(City &city, Recorder &rec);
StepSnap snapshotStep(const City &city);

std::vector<std::string> tokenize(const std::string &line);
bool parseInt(const std::string &token, ll &out);
bool parseRange(const std::string &token, ll low, ll high, ll &out);
bool isName(const std::string &token);
ll floorDiv(ll numerator, ll denominator);

std::vector<std::string> cmdInit(City &city, const std::vector<std::string> &tokens);
std::vector<std::string> cmdAdd(City &city, const std::vector<std::string> &tokens, Recorder &rec);
std::vector<std::string> cmdDrop(City &city, const std::vector<std::string> &tokens, Recorder &rec);
std::vector<std::string> cmdSignal(City &city, const std::vector<std::string> &tokens, Recorder &rec);
std::vector<std::string> cmdStep(City &city, const std::vector<std::string> &tokens, Recorder &rec);

std::string roadView(const Road &road);
std::vector<const Road *> matching(const City &city, const std::string *node, ll minQueue);
ll congestionBp(const Road &road);
std::vector<std::string> cmdQuery(City &city, const std::vector<std::string> &tokens);

std::vector<std::string> cmdRank(City &city, const std::vector<std::string> &tokens);

ll medianQueue(const City &city);
std::string gradeFor(ll serviceBp);
ll serviceRatio(const City &city);
std::vector<std::string> cmdStats(const City &city, const std::vector<std::string> &tokens);

std::vector<std::string> dispatch(City &city, Recorder &rec, const std::string &line);

#endif

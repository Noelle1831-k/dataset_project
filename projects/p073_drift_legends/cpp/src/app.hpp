#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

const long long INT_LIMIT = 2000000000LL;
const int UNDO_DEPTH = 48;
const int RUN_LIMIT = 512;

struct Car {
    std::string id;
    int grip;
    int power;
    int mass;
};

struct Corner {
    int idealAngle;
    int tightness;
};

struct Track {
    std::string id;
    int bonus;
    std::vector<Corner> corners;
};

struct SnapshotRecord {
    std::string kind;
    long long score;
    int combo;
    int maxCombo;
    int fuel;
    int drifts;
    int cornerIndex;
    int gripBp;
    int powerBp;
    int weightBp;
};

struct Session {
    std::string car;
    std::string track;
    int fuelCap;
    int fuel;
    int gripBp;
    int powerBp;
    int weightBp;
    long long score;
    int combo;
    int maxCombo;
    int drifts;
    int cornerIndex;
    std::vector<SnapshotRecord> history;
};

struct Run {
    int runId;
    std::string car;
    std::string track;
    long long score;
    int drifts;
    int maxCombo;
};

struct Garage {
    std::vector<Run> runs;
    int nextId;
};

struct App {
    Session session;
    bool hasSession;
    Garage garage;
};

struct DriftResult {
    bool ok;
    std::string err;
    long long gain;
    int combo;
    int cost;
};

struct SetupResult {
    bool ok;
    std::string err;
};

struct FinishResult {
    bool ok;
    std::string err;
    Run run;
};

struct Stats {
    int runs;
    long long total;
    long long mean;
    long long median;
    long long max;
    long long min;
    int topCombo;
    int cars;
    int tracks;
};

std::vector<std::string> tokenize(const std::string &line);
bool parseInt(const std::string &tok, long long &out);
bool parseArgs(const std::vector<std::string> &tokens, std::vector<long long> &out);
bool inRange(long long value, long long low, long long high);

const Car *findCar(const std::string &id);
const Track *findTrack(const std::string &id);
Corner cornerAt(const Track &track, int index);
Session newSession(const Car &car, const Track &track, int fuel);
SnapshotRecord snapshot(const Session &session, const std::string &kind);
void pushHistory(Session &session, const SnapshotRecord &record);
bool archiveRun(Garage &garage, const Run &run, Run &out);
bool dropRun(Garage &garage, int runId, Run &out);

DriftResult applyDrift(Session &session, const Car &car, const Track &track,
                       long long angle, long long speed, long long ticks);
SetupResult applySetup(Session &session, long long gripBp, long long powerBp, long long weightBp);
FinishResult finishRun(Session &session, Garage &garage, const Car &car, const Track &track);

bool undo(Session &session, SnapshotRecord &out);
int recordCount(const Session &session);
int replay(Session &session, std::vector<SnapshotRecord> &records);

std::string formatState(const Session &session, const Track &track);
std::vector<Run> filterRuns(const std::vector<Run> &runs, const std::string *carId);
std::vector<std::string> collectIds(const std::vector<Run> &runs, bool byCar);
long long totalScore(const std::vector<Run> &runs);

std::vector<Run> rankRuns(const std::vector<Run> &runs, int limit);
std::vector<std::string> formatRank(const std::vector<Run> &entries);

Stats computeStats(const std::vector<Run> &runs);
std::string formatStats(const Stats &stats);

#endif

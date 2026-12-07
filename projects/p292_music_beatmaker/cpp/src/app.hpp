#ifndef APP_HPP
#define APP_HPP

#include <string>
#include <vector>

const int MAX_HITS = 128;
const int MAX_HISTORY = 128;
const int KIND_ADD = 1;
const int KIND_SET = 2;
const int KIND_DEL = 3;

struct Hit {
    std::string id;
    std::string sound;
    int step = 0;
    int vel = 0;
};

struct UndoRec {
    int kind = 0;
    std::string id;
    Hit old;
    bool hasOld = false;
};

struct App {
    int bpm = 120;
    int swing = 50;
    int grid = 4;
    std::vector<Hit> hits;
    std::vector<UndoRec> history;
};

struct Stats {
    int hits = 0;
    int sounds = 0;
    int steps = 0;
    int totalVel = 0;
    int meanVel = 0;
    int medianVel = 0;
    int minStep = -1;
    int maxStep = -1;
    int densityBp = 0;
};

struct RankEntry {
    Hit hit;
    int score = 0;
};

struct RankRow {
    int rank = 0;
    std::string id;
    int score = 0;
};

App makeApp();
Hit *findHit(App &app, const std::string &id);
bool putHit(App &app, const Hit &hit);
bool dropHit(App &app, const std::string &id);
std::vector<Hit> allHits(const App &app);
int distinctSounds(const App &app);
int distinctSteps(const App &app);

std::vector<std::string> splitLine(const std::string &line);
bool parseIntStrict(const std::string &token, int &value);
bool isId(const std::string &token);
bool isSound(const std::string &token);
bool isField(const std::string &token);
int bounded(const std::string &token, int low, int high, int &value);

void pushUndo(App &app, int kind, const std::string &id, const Hit *old);
bool undoLast(App &app, UndoRec &record);
int historyDepth(const App &app);

std::string addHit(App &app, const std::string &id, const std::string &sound,
                   int step, int velocity);
std::string setHit(App &app, const std::string &id, const std::string &field,
                   const std::string &soundValue, int numberValue);
std::string deleteHit(App &app, const std::string &id);
void changeConfig(App &app, int bpm, int swing, int grid);

bool matchesSound(const Hit &hit, const std::string &sound);
bool inRange(const Hit &hit, int low, int high);
std::vector<Hit> filterHits(const App &app, const std::string &sound);
std::vector<Hit> queryHits(const App &app, const std::string &sound,
                           int low, int high);
int countSteps(const App &app, const std::string &sound, int low, int high);

int scoreEvent(const App &app, const Hit &hit);
std::vector<RankEntry> rankAll(const App &app);
std::vector<RankRow> topRanked(const App &app, int limit);

Stats computeStats(const App &app);
std::string formatStats(const Stats &stats);

#endif

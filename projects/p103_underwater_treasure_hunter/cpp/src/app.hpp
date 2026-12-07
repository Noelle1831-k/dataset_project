#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <string>
#include <vector>

struct Site {
    std::string id;
    int depth;
    int hazard;
};

struct Treasure {
    std::string id;
    std::string site;
    int value;
    int weight;
};

struct Snapshot {
    int oxygen;
    int current;
    int score;
    int ops;
    int dives;
    int scans;
    std::vector<int> visits;
    std::vector<char> revealed;
    std::vector<char> collected;
};

struct State {
    bool initialized;
    int oxygen;
    int capacity;
    int current;
    int score;
    int ops;
    int undos;
    int dives;
    int scans;
    std::vector<int> visits;
    std::vector<char> revealed;
    std::vector<char> collected;
    std::vector<Snapshot> history;
};

extern const Site SITES[];
extern const int SITE_COUNT;
extern const Treasure TREASURES[];
extern const int TREASURE_COUNT;

std::vector<std::string> splitLine(const std::string &line);
bool parseInteger(const std::string &token, long long &value);
bool parsePositive(const std::string &token, int limit, int &value);
bool parseCount(const std::vector<std::string> &tokens, std::size_t index,
                int default_value, int limit, int &value);

State createState(int oxygen, int capacity);
int findSite(const std::string &id);
int findTreasure(const std::string &id);
int usedWeight(const State &state);
int visitedCount(const State &state);
int availableCount(const State &state, int site_index);
std::string siteStateName(const State &state, int index);
std::string treasureStateName(const State &state, int index);
Snapshot snapshotState(const State &state);
void restoreState(State &state, const Snapshot &snapshot);

void pushHistory(State &state);
void undoCommand(State &state);

State initCommand(int oxygen, int capacity);
void diveCommand(State &state, const std::string &site_id);
void scanCommand(State &state);
void collectCommand(State &state, const std::string &treasure_id);

void queryCommand(State &state, const std::vector<std::string> &args);
void rankCommand(State &state, int limit);
void statsCommand(State &state);

#endif

#ifndef PM_APP_HPP
#define PM_APP_HPP

#include <cstddef>
#include <cstdio>
#include <string>
#include <vector>

namespace pm {

const int INT_LIMIT = 1000000000;
const int ID_MAX_LEN = 16;
const int MAX_PROJECTS = 200;
const int MAX_HISTORY = 256;
const int PROGRESS_MAX = 1000;
const int PROGRESS_PER_UNIT = 3;
const int SPEND_PER_UNIT = 2;

const int STATUS_ACTIVE = 0;
const int STATUS_DONE = 1;
const int STATUS_LATE = 2;

struct Project {
    std::string id;
    int cost;
    int deadline;
    int priority;
    int units;
    int progress;
    int spent;
    int status;
    bool active;
};

struct Snapshot {
    int tick;
    int budgetUsed;
    std::vector<Project> projects;
};

struct State {
    int orgBudget;
    int tick;
    int budgetUsed;
    bool initialized;
    std::vector<Project> projects;
    std::vector<Snapshot> history;

    State();
    void reset(int budget);
    Project *find(const std::string &id);
    int liveCount() const;
    bool slotsFree() const;
};

Project makeProject(const std::string &id, int cost, int deadline, int priority);

std::vector<std::string> tokenize(const std::string &line);
bool parseInteger(const std::string &token, int &out);
bool parseRange(const std::string &token, int low, int high, int &out);
bool validId(const std::string &token);
bool arity(const std::vector<std::string> &tokens, int expected);

void pushHistory(State &state);
bool undoLast(State &state);
int historyDepth(const State &state);

int statusOf(const Project &project, int tick);
const char *statusName(int code);
std::vector<Project *> liveProjects(State &state);
void statusCounts(const State &state, int &active, int &done, int &late);
int progressTotal(const State &state);
int spentTotal(const State &state);
int budgetLeft(const State &state);

const char *addProject(State &state, const std::string &id, int cost, int deadline, int priority);
const char *allocProject(State &state, const std::string &id, int units);
const char *dropProject(State &state, const std::string &id);
void advanceTicks(State &state, int steps);

int scoreOf(const Project &project);
std::vector<Project *> rankedRows(State &state);
std::vector<Project *> topK(State &state, int limit);

int averageProgress(const State &state);
std::string statsLine(const State &state);

bool dispatch(State &state, const std::vector<std::string> &tokens);

}

#endif

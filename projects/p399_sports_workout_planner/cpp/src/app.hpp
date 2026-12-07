#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cctype>
#include <string>
#include <vector>
#include <algorithm>

struct Exercise {
    std::string id;
    std::string type;
    int sets = 0;
    int reps = 0;
    int load = 0;
    int duration = 0;
    int sessions = 0;
    int totalReps = 0;
    int rpeMax = 0;
};

struct Action {
    std::string kind;
    std::string id;
    bool hasSnap = false;
    Exercise snap;
};

struct State {
    bool ready = false;
    std::string sport;
    std::string goal;
    int target = 0;
    int count = 0;
    int historyCount = 0;
    Exercise exercises[500];
    Action history[1000];
};

struct QuerySpec {
    std::string mode;
    std::string type;
    bool hasType = false;
    std::string error;
};

struct Summary {
    int total = 0;
    long long planned = 0;
    int done = 0;
    int sessions = 0;
    long long reps = 0;
    int avg = 0;
    int target = 0;
    int progress = 0;
    std::string top;
};

extern const std::vector<std::string> SPORTS;
extern const std::vector<std::string> GOALS;
extern const std::vector<std::string> TYPES;

std::vector<std::string> splitLine(const std::string &line);
bool parseInteger(const std::string &token, long long &out);
bool inRange(const std::string &token, int low, int high, int &out);
bool parseId(const std::string &token, std::string &out);
bool parseChoice(const std::string &token, const std::vector<std::string> &choices,
                 std::string &out);
QuerySpec parseQueryMode(const std::vector<std::string> &tokens);

State blankState();
Exercise createRecord(const std::string &exId, const std::string &kind,
                      int setsCount, int reps, int load, int duration);
Exercise *lookupExercise(State &state, const std::string &exId);
const Exercise *lookupExercise(const State &state, const std::string &exId);
bool insertExercise(State &state, const Exercise &record);
bool deleteExercise(State &state, const std::string &exId);
std::vector<int> sortedIndices(const State &state);
void restoreExercise(Exercise &target, const Exercise &snapshot);

void recordAction(State &state, const std::string &kind, const std::string &exId,
                  const Exercise *snapshot);
bool undoAction(State &state, std::string &kind, std::string &exId);

int baseScore(const Exercise &record);
int recordScore(const Exercise &record);
std::vector<const Exercise *> orderedRecords(const State &state);
std::vector<const Exercise *> topRecords(const State &state, int limit);
const Exercise *bestRecord(const State &state);

Summary summarize(const State &state);
std::string formatStats(const State &state);
int recoveryDays(const State &state);
std::vector<std::string> formatTips(const State &state);

std::string initPlanner(State &state, const std::vector<std::string> &tokens);
std::string addExercise(State &state, const std::vector<std::string> &tokens);
std::string updateExercise(State &state, const std::vector<std::string> &tokens);
std::string removeExercise(State &state, const std::vector<std::string> &tokens);
std::string logSession(State &state, const std::vector<std::string> &tokens);

std::string formatItem(const Exercise &record);
std::vector<std::string> renderList(State &state, const QuerySpec &spec);
std::vector<std::string> renderTop(State &state, const std::string &token);
std::vector<std::string> executeQuery(State &state,
                                      const std::vector<std::string> &tokens);

#endif

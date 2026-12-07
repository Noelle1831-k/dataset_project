#ifndef TIMEPLANPLUS_APP_HPP
#define TIMEPLANPLUS_APP_HPP

#include <cstddef>
#include <string>
#include <vector>

const int UNDO_LIMIT = 64;
const int TASK_CAP = 100000;

struct Task {
    std::string id;
    int prio;
    int deadline;
    int start;
    int dur;
    int done;
};

struct Habit {
    std::string name;
    int count;
    int streak;
    int best;
};

struct Snapshot {
    std::vector<Task> tasks;
    std::vector<Habit> habits;
};

struct AppState {
    std::vector<Task> tasks;
    std::vector<Habit> habits;
    std::vector<Snapshot> undo;
    std::vector<Snapshot> redo;
};

struct Row {
    std::string id;
    Task task;
    int left;
};

struct Placed {
    std::string id;
    int cursor;
    int left;
};

struct PlanResult {
    std::vector<Placed> placed;
    std::vector<Row> skipped;
    int used;
};

std::vector<std::string> splitLine(const std::string &line);
bool parseInteger(const std::string &text, int &value);
std::string parseBounded(const std::string &text, int low, int high, int &value);
bool validId(const std::string &text);
std::string parseId(const std::string &text, std::string &value);

AppState newState();
std::string taskStatus(const Task &task);
int remaining(const Task &task);
Task *findTask(AppState &state, const std::string &id);
Habit &habitEntry(AppState &state, const std::string &name);
Snapshot cloneSnapshot(const AppState &state);
void restoreSnapshot(AppState &state, const Snapshot &snapshot);

std::string doAdd(AppState &state, const std::vector<std::string> &args);
std::string doUpd(AppState &state, const std::vector<std::string> &args);
std::string doDel(AppState &state, const std::vector<std::string> &args);
std::string doLog(AppState &state, const std::vector<std::string> &args);
std::string doHabit(AppState &state, const std::vector<std::string> &args);

void pushSnapshot(AppState &state);
std::string doUndo(AppState &state);
std::string doRedo(AppState &state);

std::vector<Row> collectTasks(const AppState &state, const std::string &status);
std::vector<Row> openCandidates(const AppState &state);
struct Totals {
    int count;
    int done;
    int open;
    int totalDur;
    int totalDone;
    std::vector<int> durations;
    int habits;
    int habitSum;
    int bestStreak;
};
Totals totals(const AppState &state);

bool topCompare(const Row &left, const Row &right);
std::vector<Row> rankTasks(const std::vector<Row> &rows);
std::vector<Row> sortForPlan(const std::vector<Row> &rows);
PlanResult pickWithin(const std::vector<Row> &rows, int budget);

int medianInt(std::vector<int> values);
std::string formatStats(const AppState &state);
std::string formatPlan(const AppState &state, int budget);
std::string formatTop(const AppState &state, int limit);

std::string runCommand(AppState &state, const std::vector<std::string> &tokens);

#endif

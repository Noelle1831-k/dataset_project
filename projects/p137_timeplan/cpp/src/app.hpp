#ifndef TIMEPLAN_APP_HPP
#define TIMEPLAN_APP_HPP

#include <string>
#include <vector>

const int MIN_INT = -1000000000;
const int MAX_INT = 1000000000;
const int MAX_TASKS = 256;
const int MAX_HISTORY = 4096;

struct Task {
    int id;
    int deadline;
    int duration;
    int priority;
    int progress;
    bool done;
};

struct Action {
    std::string kind;
    Task snapshot;
};

struct Store {
    std::vector<Task> tasks;
    std::vector<Action> actions;
};

struct Stats {
    int count;
    int open;
    int done;
    int load;
    int avg_progress;
    int avg_priority;
    int max_priority;
    int overdue;
};

std::vector<std::string> tokenize(const std::string &line);
bool parseInteger(const std::string &token, int &value);
bool validId(int value);
bool validMode(const std::string &mode);
bool parseRange(const std::vector<std::string> &tokens, int &low, int &high);

int findTask(const Store &store, int taskId);
bool insertTask(Store &store, const Task &task);
bool eraseTaskAt(Store &store, int index, Task &removed);
bool restoreTask(Store &store, const Task &task);
void pushAction(Store &store, const std::string &kind, const Task &task);
bool popAction(Store &store, Action &action);

std::string addTask(Store &store, int taskId, int deadline, int duration, int priority);
std::string updateTask(Store &store, int taskId, int deadline, int duration, int priority);
std::string deleteTask(Store &store, int taskId);
std::string completeTask(Store &store, int taskId);

void recordAction(Store &store, const std::string &kind, const Task &task);
bool undoActions(Store &store, int count);

std::vector<Task> selectTasks(const Store &store, const std::string &mode, int low, int high);
std::string formatTask(const Task &task);
std::vector<std::string> listRows(const Store &store, const std::string &mode, int low, int high);

bool comesBefore(const Task &left, const Task &right);
std::vector<Task> mergeRuns(const std::vector<Task> &left, const std::vector<Task> &right);
std::vector<Task> mergeSort(const std::vector<Task> &items);
std::vector<Task> scheduleOrder(const Store &store);

Stats buildStats(const Store &store, int now);
std::vector<std::string> statsRows(const Store &store, int now);

std::vector<std::string> scheduleRows(const Store &store, int horizon);
std::vector<std::string> dispatch(Store &store, const std::vector<std::string> &tokens);

#endif

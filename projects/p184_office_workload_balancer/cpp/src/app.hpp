#ifndef OWB_APP_HPP
#define OWB_APP_HPP

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <sstream>
#include <string>
#include <vector>

using ll = long long;

struct Employee {
    int id;
    std::string name;
    std::string skill;
    int capacity;
};

struct Task {
    int id;
    std::string project;
    std::string skill;
    int effort;
    int priority;
    std::string status;
    int emp;
};

enum UndoKind {
    UNDO_DEL_EMP = 1,
    UNDO_DEL_TASK = 2,
    UNDO_RESTORE_TASK = 3
};

struct UndoRecord {
    int kind;
    Employee emp;
    Task task;
};

struct Store {
    std::vector<Employee> emps;
    std::vector<Task> tasks;
    std::vector<UndoRecord> history;
};

struct RankView {
    int id;
    std::string name;
    ll load;
    ll remaining;
};

struct Stats {
    int emps;
    int tasks;
    int active;
    int done;
    int pending;
    ll effort;
    ll mean;
    ll maxLoad;
};

namespace parser {
std::vector<std::string> splitLine(const std::string &line);
std::string upperAscii(const std::string &text);
bool parseInteger(const std::string &token, int low, int high, int &value);
bool validToken(const std::string &token);
bool validateEmployeeArgs(const std::vector<std::string> &args, Employee &record, std::string &error);
bool validateTaskArgs(const std::vector<std::string> &args, Task &record, std::string &error);
bool parseTaskId(const std::vector<std::string> &args, int &taskId, std::string &error);
}

namespace store {
Store makeStore();
int findEmp(const Store &state, int empId);
int findTask(const Store &state, int taskId);
ll empLoad(const Store &state, int empId);
int activeTaskCount(const Store &state, int empId);
void insertEmp(Store &state, const Employee &emp);
void insertTask(Store &state, const Task &task);
bool removeEmp(Store &state, int empId);
bool removeTask(Store &state, int taskId);
void pushHistory(Store &state, const UndoRecord &record);
Task cloneTask(const Task &task);
}

namespace history {
void recordEmpAdd(Store &state, const Employee &emp);
void recordTaskAdd(Store &state, const Task &task);
void recordTaskChange(Store &state, const Task &task);
void recordTaskDelete(Store &state, const Task &task);
std::vector<std::string> undoLast(Store &state);
}

namespace query {
std::vector<int> filterTasks(const Store &state, const std::string &status);
bool isEligible(const Store &state, const Employee &emp, const Task &task);
std::vector<int> skillCandidates(const Store &state, const Task &task);
std::vector<std::string> cmdList(const Store &state, const std::vector<std::string> &args);
}

namespace mutations {
std::vector<std::string> cmdAdd(Store &state, const std::vector<std::string> &args);
std::vector<std::string> cmdTask(Store &state, const std::vector<std::string> &args);
std::vector<std::string> cmdSet(Store &state, const std::vector<std::string> &args);
std::vector<std::string> cmdAuto(Store &state, const std::vector<std::string> &args);
std::vector<std::string> cmdDone(Store &state, const std::vector<std::string> &args);
std::vector<std::string> cmdDelete(Store &state, const std::vector<std::string> &args);
}

namespace ranking {
std::vector<RankView> employeeViews(const Store &state);
std::vector<RankView> rankEmployees(const Store &state);
std::vector<std::string> cmdTop(const Store &state, const std::vector<std::string> &args);
}

namespace analytics {
Stats summarize(const Store &state);
std::vector<std::string> cmdStats(const Store &state, const std::vector<std::string> &args);
}

std::vector<std::string> dispatch(Store &state, const std::string &line);
int runStream();

#endif

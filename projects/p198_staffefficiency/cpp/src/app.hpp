#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <string>
#include <utility>
#include <vector>

struct Employee {
    int id;
    std::string role;
    int skill;
    int perf;
    int wage;
    int trainings;
    int completed;
    std::string task;
    int priority;
    int effort;
};

struct Snapshot {
    int budget;
    int step;
    std::vector<Employee> employees;
};

struct HistoryEntry {
    std::string label;
    Snapshot snap;
};

struct State {
    bool initialized;
    int budget;
    int capacity;
    int step;
    std::vector<Employee> employees;
    std::vector<HistoryEntry> history;
};

struct CliError {
    std::string code;
    explicit CliError(const std::string &value) : code(value) {}
};

std::vector<std::string> splitLine(const std::string &line);
bool isWordChar(char ch);
int parseIntRange(const std::string &token, int low, int high);
std::string parseWord(const std::string &token, int maxLen);
void requireCount(const std::vector<std::string> &tokens, std::size_t count);

Employee makeEmployee(int id, const std::string &role, int skill, int wage);
Employee cloneEmployee(const Employee &emp);
State createState(int budget, int capacity);
Employee *findEmployee(State &state, int id);
bool removeEmployee(State &state, int id);
std::vector<Employee> sortedEmployees(const State &state);
int totalWage(const State &state);
int activeTasks(const State &state);

extern const int MAX_HISTORY;
Snapshot takeSnapshot(const State &state);
void recordHistory(State &state, const std::string &label);
bool undoHistory(State &state, std::string &label);
int historyDepth(const State &state);
void clearHistory(State &state);

extern const int PROGRAM_COST[4];
extern const int PROGRAM_SKILL[4];
extern const int PROGRAM_PERF[4];
void hireEmployee(State &state, int id, const std::string &role, int skill, int wage);
void assignTask(State &state, int id, const std::string &task, int priority, int effort);
int giveFeedback(State &state, int id, int delta);
int trainEmployee(State &state, int id, int program);
void fireEmployee(State &state, int id);
int runTick(State &state);

std::string employeeLine(const Employee &emp);
std::vector<std::string> listRecords(const State &state);
std::vector<Employee> queryRole(const State &state, const std::string &role);

int efficiency(const Employee &emp);
std::vector<std::pair<Employee, int>> ranked(State &state, int limit);

int medianValue(const std::vector<int> &values);
std::string statsLine(const State &state);

#endif

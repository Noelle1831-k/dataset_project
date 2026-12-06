#ifndef P158_APP_HPP
#define P158_APP_HPP

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

const int MAX_EMPS = 128;
const int MAX_TASKS = 512;
const int MAX_SKILLS = 8;
const long long MAX_INT = 1000000000LL;

struct Employee {
    int id;
    std::string name;
    std::vector<std::string> skills;
    int cap;
};

struct Task {
    int id;
    std::string title;
    std::string skill;
    int hours;
    int priority;
    int deadline;
    int emp;
    int pct;
};

struct Store {
    std::map<int, Employee> emps;
    std::map<int, Task> tasks;
};

struct Delta {
    std::string kind;
    int id;
    int prevEmp;
    int prevPct;
};

typedef std::vector<Delta> History;

/* parser.cpp */
std::vector<std::string> tokenize(const std::string &line);
bool parseInteger(const std::string &tok, long long &out);
bool isWord(const std::string &tok, std::size_t limit);
bool parseSkills(const std::string &tok, std::vector<std::string> &out);
bool inRange(long long value, int low, int high);

/* store.cpp */
Employee *findEmp(Store &st, int eid);
Task *findTask(Store &st, int tid);
void insertEmp(Store &st, const Employee &emp);
void insertTask(Store &st, const Task &task);
bool deleteEmp(Store &st, int eid);
bool deleteTask(Store &st, int tid);
std::string taskState(const Task &task);
bool isActive(const Task &task);
int empLoad(Store &st, int eid);
int empActiveCount(Store &st, int eid);
std::vector<Task *> empTasks(Store &st, int eid);
bool empHasSkill(const Employee &emp, const std::string &skill);
int utilBp(int load, int capacity);
std::vector<Employee *> sortedEmps(Store &st);
std::vector<Task *> sortedTasks(Store &st);

/* mutations.cpp */
std::string addEmp(Store &st, const std::vector<std::string> &toks, History &hist);
std::string addTask(Store &st, const std::vector<std::string> &toks, History &hist);
std::string assignTask(Store &st, const std::vector<std::string> &toks, History &hist);
std::string moveTask(Store &st, const std::vector<std::string> &toks, History &hist);
std::string progressTask(Store &st, const std::vector<std::string> &toks, History &hist);

/* history.cpp */
void record(History &hist, const Delta &delta);
std::string undo(Store &st, History &hist);
std::string peekKind(const History &hist);

/* query.cpp */
std::vector<std::string> report(Store &st, const std::vector<std::string> &toks);

/* ranking.cpp */
std::vector<std::string> rankEmps(Store &st, int k);
int employeeUtil(Store &st, const Employee &emp, int &loadOut, int &activeOut);

/* analytics.cpp */
std::string formatTask(const Task &task);
int prioritySum(Store &st);
int avgPriorityBp(Store &st);
std::vector<std::string> statsLines(Store &st, int day);

#endif

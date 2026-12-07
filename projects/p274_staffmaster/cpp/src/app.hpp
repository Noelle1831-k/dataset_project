#pragma once

#include <algorithm>
#include <cstddef>
#include <string>
#include <vector>

struct Employee {
    std::string eid;
    std::string name;
    std::string role;
    int skill;
    int salary;
    int morale;
    std::string task;
    int hours;
};

struct State {
    int capacity;
    int budget;
    int week;
    bool ready;
    std::vector<Employee> employees;
    State() : capacity(0), budget(0), week(0), ready(false) {}
};

struct Snapshot {
    int capacity;
    int budget;
    int week;
    std::string label;
    std::vector<Employee> employees;
};

struct CommandError {
    std::string code;
    explicit CommandError(const std::string &value) : code(value) {}
};

class History {
public:
    std::vector<Snapshot> snapshots;
    int limit;
    History();
    Snapshot makeSnapshot(const State &state, const std::string &label);
    void push(const Snapshot &snapshot);
    std::string restore(State &state);
    void reset();
};

std::vector<std::string> splitLine(const std::string &line);
int parseInteger(const std::string &token, int low, int high);
bool validToken(const std::string &token);
std::string normalizeUpper(const std::string &token);
std::string parseRole(const std::string &token);
std::string parseTask(const std::string &token);
int clampInt(int value, int low, int high);
int taskBonus(const std::string &task);

State freshState(int capacity, int budget);
int findEmployee(const State &state, const std::string &eid);
void addEmployee(State &state, const Employee &employee);
void removeAt(State &state, int index);
int payrollTotal(const State &state);

void requireReady(const State &state);
std::string hire(State &state, const std::vector<std::string> &args);
std::string act(State &state, const std::string &eid, const std::string &action,
                const std::vector<std::string> &args);
std::string fire(State &state, const std::string &eid);
int tick(State &state, int weeks);

std::vector<Employee> filterEmployees(const State &state, const std::string &roleToken,
                                      const std::string &minSkillToken,
                                      const std::string &minMoraleToken);

int productivity(const Employee &employee);
std::vector<Employee> ranked(const State &state);
std::vector<Employee> top(const State &state, int count);
std::string topLine(const State &state, int count);

int average(const std::vector<int> &values);
std::string statsLine(const State &state);
std::string stateLine(const State &state);
std::string filterLine(const std::vector<Employee> &found);
std::string tickLine(const State &state, int payroll);

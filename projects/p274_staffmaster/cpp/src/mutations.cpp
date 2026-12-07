#include "app.hpp"

using namespace std;

void requireReady(const State &state) {
    if (!state.ready) {
        throw CommandError("STATE");
    }
}

string hire(State &state, const vector<string> &args) {
    requireReady(state);
    if (args.size() != 6) {
        throw CommandError("ARG");
    }
    string eid = args[0];
    string name = args[1];
    if (!validToken(eid) || !validToken(name)) {
        throw CommandError("TOKEN");
    }
    if (findEmployee(state, eid) >= 0) {
        throw CommandError("DUP");
    }
    if (static_cast<int>(state.employees.size()) >= state.capacity) {
        throw CommandError("FULL");
    }
    string role = parseRole(args[2]);
    int skill = parseInteger(args[3], 0, 100);
    int salary = parseInteger(args[4], 1, 5000);
    int morale = parseInteger(args[5], 0, 100);
    Employee employee{eid, name, role, skill, salary, morale, "IDLE", 40};
    addEmployee(state, employee);
    return eid;
}

string act(State &state, const string &eid, const string &action,
           const vector<string> &args) {
    requireReady(state);
    int index = findEmployee(state, eid);
    if (index < 0) {
        throw CommandError("ID");
    }
    Employee &employee = state.employees[index];
    if (action == "train") {
        if (args.size() != 1) {
            throw CommandError("ARG");
        }
        int amount = parseInteger(args[0], 1, 20);
        if (employee.skill >= 100) {
            throw CommandError("LIMIT");
        }
        int cost = amount * 75;
        if (state.budget < cost) {
            throw CommandError("FUNDS");
        }
        state.budget -= cost;
        employee.skill = clampInt(employee.skill + amount, 0, 100);
        return "train";
    }
    if (action == "feedback") {
        if (args.size() != 1) {
            throw CommandError("ARG");
        }
        int delta = parseInteger(args[0], -20, 20);
        employee.morale = clampInt(employee.morale + delta, 0, 100);
        return "feedback";
    }
    if (action == "assign") {
        if (args.size() != 2) {
            throw CommandError("ARG");
        }
        employee.task = parseTask(args[0]);
        employee.hours = parseInteger(args[1], 1, 80);
        return "assign";
    }
    throw CommandError("ACTION");
}

string fire(State &state, const string &eid) {
    requireReady(state);
    int index = findEmployee(state, eid);
    if (index < 0) {
        throw CommandError("ID");
    }
    removeAt(state, index);
    return eid;
}

int tick(State &state, int weeks) {
    requireReady(state);
    int payroll = payrollTotal(state);
    int cost = payroll * weeks;
    if (state.budget < cost) {
        throw CommandError("FUNDS");
    }
    for (int week = 0; week < weeks; week += 1) {
        for (size_t i = 0; i < state.employees.size(); i += 1) {
            Employee &employee = state.employees[i];
            int fatigue = 1;
            if (employee.hours > 50) {
                fatigue += 2;
            } else if (employee.hours >= 30) {
                fatigue += 1;
            }
            if (employee.morale < 25) {
                fatigue += 1;
            }
            employee.morale = clampInt(employee.morale - fatigue, 0, 100);
            if (employee.task != "IDLE") {
                employee.skill = clampInt(employee.skill + employee.hours / 16, 0, 100);
            }
        }
        state.budget -= payroll;
        state.week += 1;
    }
    return payroll;
}

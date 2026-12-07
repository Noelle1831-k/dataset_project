#include "app.hpp"

#include <algorithm>
#include <string>

const int PROGRAM_COST[4] = {0, 50, 100, 150};
const int PROGRAM_SKILL[4] = {0, 4, 7, 10};
const int PROGRAM_PERF[4] = {0, 2, 3, 5};

void hireEmployee(State &state, int id, const std::string &role, int skill, int wage) {
    if (findEmployee(state, id) != nullptr) {
        throw CliError("DUP");
    }
    if (static_cast<int>(state.employees.size()) >= state.capacity) {
        throw CliError("CAP");
    }
    recordHistory(state, "HIRE");
    state.employees.push_back(makeEmployee(id, role, skill, wage));
}

void assignTask(State &state, int id, const std::string &task, int priority, int effort) {
    Employee *emp = findEmployee(state, id);
    if (emp == nullptr) {
        throw CliError("NOEMP");
    }
    if (emp->task != "-") {
        throw CliError("BUSY");
    }
    recordHistory(state, "ASSIGN");
    emp->task = task;
    emp->priority = priority;
    emp->effort = effort;
}

int giveFeedback(State &state, int id, int delta) {
    Employee *emp = findEmployee(state, id);
    if (emp == nullptr) {
        throw CliError("NOEMP");
    }
    recordHistory(state, "FEEDBACK");
    emp->perf = std::min(100, std::max(0, emp->perf + delta));
    return emp->perf;
}

int trainEmployee(State &state, int id, int program) {
    Employee *emp = findEmployee(state, id);
    if (emp == nullptr) {
        throw CliError("NOEMP");
    }
    int cost = PROGRAM_COST[program];
    if (state.budget < cost) {
        throw CliError("BUDGET");
    }
    recordHistory(state, "TRAIN");
    state.budget -= cost;
    emp->trainings += 1;
    emp->skill = std::min(100, emp->skill + PROGRAM_SKILL[program]);
    emp->perf = std::min(100, emp->perf + PROGRAM_PERF[program]);
    return emp->skill;
}

void fireEmployee(State &state, int id) {
    Employee *emp = findEmployee(state, id);
    if (emp == nullptr) {
        throw CliError("NOEMP");
    }
    recordHistory(state, "FIRE");
    removeEmployee(state, id);
}

int runTick(State &state) {
    int payroll = totalWage(state);
    if (payroll > state.budget) {
        throw CliError("BUDGET");
    }
    recordHistory(state, "TICK");
    int completedNow = 0;
    for (Employee &emp : state.employees) {
        if (emp.task != "-") {
            int progress = 1 + emp.skill / 20;
            if (emp.effort <= progress) {
                int oldPriority = emp.priority;
                emp.task = "-";
                emp.priority = 0;
                emp.effort = 0;
                emp.completed += 1;
                emp.perf = std::min(100, emp.perf + 2 + oldPriority * 2);
                completedNow += 1;
            } else {
                emp.effort -= progress;
            }
        } else {
            emp.perf = std::max(0, emp.perf - 1);
        }
    }
    state.budget -= payroll;
    state.step += 1;
    return completedNow;
}

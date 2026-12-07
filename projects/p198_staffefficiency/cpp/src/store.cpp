#include "app.hpp"

#include <algorithm>
#include <string>
#include <vector>

Employee makeEmployee(int id, const std::string &role, int skill, int wage) {
    Employee emp;
    emp.id = id;
    emp.role = role;
    emp.skill = skill;
    emp.perf = 50;
    emp.wage = wage;
    emp.trainings = 0;
    emp.completed = 0;
    emp.task = "-";
    emp.priority = 0;
    emp.effort = 0;
    return emp;
}

Employee cloneEmployee(const Employee &emp) {
    Employee copy = emp;
    return copy;
}

State createState(int budget, int capacity) {
    State state;
    state.initialized = true;
    state.budget = budget;
    state.capacity = capacity;
    state.step = 0;
    state.employees.clear();
    state.history.clear();
    return state;
}

Employee *findEmployee(State &state, int id) {
    for (Employee &emp : state.employees) {
        if (emp.id == id) {
            return &emp;
        }
    }
    return nullptr;
}

bool removeEmployee(State &state, int id) {
    for (std::size_t index = 0; index < state.employees.size(); index += 1) {
        if (state.employees[index].id == id) {
            state.employees.erase(state.employees.begin() + static_cast<long>(index));
            return true;
        }
    }
    return false;
}

std::vector<Employee> sortedEmployees(const State &state) {
    std::vector<Employee> ordered = state.employees;
    std::sort(ordered.begin(), ordered.end(), [](const Employee &left, const Employee &right) {
        return left.id < right.id;
    });
    return ordered;
}

int totalWage(const State &state) {
    int total = 0;
    for (const Employee &emp : state.employees) {
        total += emp.wage;
    }
    return total;
}

int activeTasks(const State &state) {
    int count = 0;
    for (const Employee &emp : state.employees) {
        if (emp.task != "-") {
            count += 1;
        }
    }
    return count;
}

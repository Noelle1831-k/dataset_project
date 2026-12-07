#include "app.hpp"

using namespace std;

State freshState(int capacity, int budget) {
    State state;
    state.capacity = capacity;
    state.budget = budget;
    state.week = 0;
    state.ready = true;
    return state;
}

int findEmployee(const State &state, const string &eid) {
    for (size_t i = 0; i < state.employees.size(); i += 1) {
        if (state.employees[i].eid == eid) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

void addEmployee(State &state, const Employee &employee) {
    state.employees.push_back(employee);
}

void removeAt(State &state, int index) {
    state.employees.erase(state.employees.begin() + index);
}

int payrollTotal(const State &state) {
    int total = 0;
    for (size_t i = 0; i < state.employees.size(); i += 1) {
        total += state.employees[i].salary;
    }
    return total;
}

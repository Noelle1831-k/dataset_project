#include "app.hpp"

#include <map>

using namespace std;

int average(const vector<int> &values) {
    int total = 0;
    for (size_t i = 0; i < values.size(); i += 1) {
        total += values[i];
    }
    if (values.empty()) {
        return 0;
    }
    return total / static_cast<int>(values.size());
}

string statsLine(const State &state) {
    vector<int> skills;
    vector<int> moods;
    vector<int> prods;
    map<string, int> roleTotals;
    for (size_t i = 0; i < state.employees.size(); i += 1) {
        const Employee &employee = state.employees[i];
        skills.push_back(employee.skill);
        moods.push_back(employee.morale);
        int score = productivity(employee);
        prods.push_back(score);
        roleTotals[employee.role] += score;
    }
    string bestRole = "-";
    int bestTotal = -1;
    map<string, int>::const_iterator it = roleTotals.begin();
    while (it != roleTotals.end()) {
        if (it->second > bestTotal) {
            bestTotal = it->second;
            bestRole = it->first;
        }
        ++it;
    }
    int prodTotal = 0;
    for (size_t i = 0; i < prods.size(); i += 1) {
        prodTotal += prods[i];
    }
    return "OK STATS count=" + to_string(state.employees.size())
        + " avg_skill=" + to_string(average(skills))
        + " avg_morale=" + to_string(average(moods))
        + " payroll=" + to_string(payrollTotal(state))
        + " avg_prod=" + to_string(average(prods))
        + " total_prod=" + to_string(prodTotal)
        + " top_role=" + bestRole;
}

string stateLine(const State &state) {
    return "OK STATE count=" + to_string(state.employees.size())
        + " capacity=" + to_string(state.capacity)
        + " budget=" + to_string(state.budget)
        + " week=" + to_string(state.week);
}

string filterLine(const vector<Employee> &found) {
    string text = "OK FILTER " + to_string(found.size());
    for (size_t i = 0; i < found.size(); i += 1) {
        text += " " + found[i].eid;
    }
    return text;
}

string tickLine(const State &state, int payroll) {
    vector<int> prods;
    for (size_t i = 0; i < state.employees.size(); i += 1) {
        prods.push_back(productivity(state.employees[i]));
    }
    return "OK TICK week=" + to_string(state.week)
        + " payroll=" + to_string(payroll)
        + " budget=" + to_string(state.budget)
        + " avg_prod=" + to_string(average(prods));
}

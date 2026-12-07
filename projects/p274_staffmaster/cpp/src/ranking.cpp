#include "app.hpp"

using namespace std;

int productivity(const Employee &employee) {
    int base = (employee.skill * employee.morale) / 100;
    int bonus = taskBonus(employee.task);
    int difference = employee.hours - 40;
    if (difference < 0) {
        difference = -difference;
    }
    int drift = difference / 10;
    return clampInt(base + bonus - drift, 0, 120);
}

bool compareRanked(const Employee &left, const Employee &right) {
    int leftScore = productivity(left);
    int rightScore = productivity(right);
    if (leftScore != rightScore) {
        return leftScore > rightScore;
    }
    return left.eid < right.eid;
}

vector<Employee> ranked(const State &state) {
    vector<Employee> ordered = state.employees;
    sort(ordered.begin(), ordered.end(), compareRanked);
    return ordered;
}

vector<Employee> top(const State &state, int count) {
    vector<Employee> ordered = ranked(state);
    if (count < static_cast<int>(ordered.size())) {
        ordered.resize(count);
    }
    return ordered;
}

string topLine(const State &state, int count) {
    vector<Employee> chosen = top(state, count);
    string text = "OK TOP " + to_string(chosen.size());
    for (size_t i = 0; i < chosen.size(); i += 1) {
        text += " " + chosen[i].eid + ":" + to_string(productivity(chosen[i]));
    }
    return text;
}

#include "app.hpp"

#include <algorithm>
#include <utility>
#include <vector>

int efficiency(const Employee &emp) {
    int score = 100;
    score += emp.skill * 3;
    score += emp.perf * 5;
    score += emp.completed * 8;
    score += emp.trainings * 2;
    score -= emp.wage / 100;
    return score;
}

std::vector<std::pair<Employee, int>> ranked(State &state, int limit) {
    std::vector<std::pair<Employee, int>> entries;
    for (const Employee &emp : state.employees) {
        entries.push_back(std::make_pair(emp, efficiency(emp)));
    }
    std::sort(entries.begin(), entries.end(), [](const std::pair<Employee, int> &left,
                                                 const std::pair<Employee, int> &right) {
        if (left.second != right.second) {
            return left.second > right.second;
        }
        return left.first.id < right.first.id;
    });
    if (limit < static_cast<int>(entries.size())) {
        entries.resize(static_cast<std::size_t>(limit));
    }
    return entries;
}

std::string scoreBand(int score) {
    if (score >= 700) {
        return "ELITE";
    }
    if (score >= 450) {
        return "STRONG";
    }
    if (score >= 250) {
        return "STEADY";
    }
    return "DEVELOPING";
}

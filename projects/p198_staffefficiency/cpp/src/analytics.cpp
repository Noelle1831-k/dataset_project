#include "app.hpp"

#include <algorithm>
#include <string>
#include <vector>

int medianValue(const std::vector<int> &values) {
    if (values.empty()) {
        return 0;
    }
    std::vector<int> ordered = values;
    std::sort(ordered.begin(), ordered.end());
    int middle = static_cast<int>(ordered.size()) / 2;
    if (ordered.size() % 2 == 1) {
        return ordered[middle];
    }
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

std::string statsLine(const State &state) {
    int count = static_cast<int>(state.employees.size());
    int skillSum = 0;
    int perfSum = 0;
    int completedSum = 0;
    int trainingSum = 0;
    int best = 0;
    std::vector<int> skills;
    for (const Employee &emp : state.employees) {
        skillSum += emp.skill;
        perfSum += emp.perf;
        completedSum += emp.completed;
        trainingSum += emp.trainings;
        skills.push_back(emp.skill);
        int score = efficiency(emp);
        if (score > best) {
            best = score;
        }
    }
    int avgSkill = 0;
    int avgPerf = 0;
    if (count > 0) {
        avgSkill = skillSum / count;
        avgPerf = perfSum / count;
    }
    std::string line = "OK STATS " + std::to_string(count) + " ";
    line += std::to_string(state.budget) + " " + std::to_string(state.capacity) + " ";
    line += std::to_string(state.step) + " " + std::to_string(avgSkill) + " ";
    line += std::to_string(avgPerf) + " " + std::to_string(medianValue(skills)) + " ";
    line += std::to_string(totalWage(state)) + " " + std::to_string(activeTasks(state)) + " ";
    line += std::to_string(completedSum) + " " + std::to_string(trainingSum) + " ";
    line += std::to_string(best);
    return line;
}
